//
// Created by bretzelus on 31/08/2026.
//

#include <sl/log.h>



log::entry::entry(rem::channel type_):type(type_),code(rem::code::Ok){}

log::entry::~entry() {
    text.clear();
}



void log::entry::reset() {
    text.clear();
    line_state = state::head;
    stage();
}

/*!
 * INPUTS state.
 * @param str_
 * @return ref to self
 */
log::entry & log::entry::operator<<(std::string str_) {
    //std::unique_lock<std::mutex> lock(log::ent::ent_mtx);
    // On vérifie si le verrou a été obtenu avec succès
    //if (lock.owns_lock()) {
        //..
        stage();
        text << str_;
        //...
    //} else {
    //    std::cout << "log::ent::operator<<(log::ctrl) : [" << rem::Rejected << "] - !lock.owns_lock(). thread id : " << std::this_thread::get_id() <<  std::endl;
    //}
    // Le mutex est automatiquement libéré ici si owns_lock() était vrai (grâce au RAII)

    return *this;
}

log::entry&  log::entry::operator<<(sl::string str_) {
    //std::unique_lock<std::mutex> lock(log::ent::ent_mtx);
    // On vérifie si le verrou a été obtenu avec succès
    //if (lock.owns_lock()) {
        //...
        stage();
        text << *str_;
        //...
    //} else {
    //    std::cout << "log::ent::operator<<(log::ctrl) : [" << rem::Rejected << "] - !lock.owns_lock(). thread id : " << std::this_thread::get_id() <<  std::endl;
    //}
    return *this;
}

log::entry & log::entry::operator<<(const char *str_) {
    //std::unique_lock<std::mutex> lock(log::ent::ent_mtx);
    // On vérifie si le verrou a été obtenu avec succès
    //if (lock.owns_lock()) {
        //...
        stage();
        text << str_;
    //} else {
    //    std::cout << "log::ent::operator<<(log::ctrl) : [" << rem::Rejected << "] - !lock.owns_lock(). thread id : " << std::this_thread::get_id() <<  std::endl;
    //}
        //...
    return *this;
}

log::entry & log::entry::operator<<(rem::channel type_) {
    //if (type_ == rem::channel::None || type_ == rem::channel::Output) return *this;
    stage();
    text << std::format(":<16", rem::render(type_));
    return *this;
}

log::entry & log::entry::operator<<(rem::code code_) {
    //std::unique_lock<std::mutex> lock(log::ent::ent_mtx);
    // On vérifie si le verrou a été obtenu avec succès
    //if (lock.owns_lock()) {
    stage();
    auto [g,col] = rem::return_code_attributes(code_);
    text << color::White << '<' << color::ansi::pair(col) << sl::grapheme::db[g] << ' ' << rem::to_string(code_) << color::White << '>' << color::R;
    //}else {
    //    std::cout << "log::ent::operator<<(log::ctrl) : [" << rem::Rejected << "] - !lock.owns_lock(). thread id : " << std::this_thread::get_id() <<  std::endl;
    //}
    return *this;
}




//
//
// log::ent & log::ent::operator<<(rem::Fn Fn_) {
//     std::unique_lock<std::mutex> lock(log::ent::ent_mtx);
//     // On vérifie si le verrou a été obtenu avec succès
//     if (lock.owns_lock()) {
//         text << '[' << color::HotPink4 << " rem::Fn is not implemented." << color::R << ']';
//     }
//     return *this;
// }

log::entry & log::entry::operator<<(rem::Action A_) {
    std::unique_lock<std::mutex> lock(log::entry::ent_mtx);
    // On vérifie si le verrou a été obtenu avec succès
    stage();
    if (lock.owns_lock()) {
        text << '['<< rem::to_string(A_) << ']';
    }
    return *this;
}

log::entry & log::entry::operator<<(ctrl ctrl_) {
    //std::unique_lock<std::mutex> lock(log::ent::ent_mtx);
    // On vérifie si le verrou a été obtenu avec succès
    //if (lock.owns_lock()) {
        switch (ctrl_) {
            case log::eol:
                log::out_file->push(*text);
                text.clear();
                line_state = state::inputs;
                break;
            case log::end:
                line_state = state::head;
                log::out_file->push(*text);
                text.clear();
                break;
            case log::push:
                log::out_file->push(*text);
                text.clear();
                line_state = state::inputs;
                break;
            case::log::time: {
                auto [g,col] = rem::function_attributes(rem::Fn::Stamp);
                //text += sl::grapheme::db[g];
                text << "[";
                text << color::ansi::pair(col);
                text << sl::string::HH_MM_SS_mmm();
                text << "]\x1b[39m";
                line_state = state::inputs;
                break;
            }
            case log::head:{
                text << log::_current_scope->location();

            }
            default: break;
        }
    //} else {
    //    std::cout << "log::ent::operator<<(log::ctrl) : [" << rem::Rejected << "] - !lock.owns_lock(). thread id : " << std::this_thread::get_id() <<  std::endl;
    //}
    return *this;
}

log::entry & log::entry::operator<<(color::value col) {

    stage();
    text << color::ansi::fg(col);
    return *this;
}

log::entry & log::entry::operator<<(color::pair colors) {
    stage();
    text << color::ansi::pair(colors);
    return *this;
}

rem::code log::entry::stage()
{
    switch (line_state) {
        case state::head:
        {
            if (type != rem::Output ) {
                text << rem::render(rem::Fn::Stamp) << color::White << "::" << rem::render(type);
            }
            else {
                text << rem::render(type) << "    ";
            }
            line_state = state::inputs;
            break;
        }
        default:break;
    }
    return rem::Done;
}


// book channels instantiation:
log::entry log::error      (rem::channel::Err         );
log::entry log::status     (rem::channel::Status      );
log::entry log::warning    (rem::channel::Warning     );
log::entry log::fatal      (rem::channel::Fatal       );
log::entry log::except     (rem::channel::Except      );
log::entry log::message    (rem::channel::Message     );
log::entry log::write      (rem::channel::Output      );
log::entry log::debug      (rem::channel::Debug       );
log::entry log::info       (rem::channel::Info        );
log::entry log::comment    (rem::channel::Comment     );
log::entry log::syntax     (rem::channel::Syntax      );
log::entry log::test       (rem::channel::Test        );
log::entry log::interrupted(rem::channel::Interrupted );
log::entry log::aborted    (rem::channel::Aborted     );
log::entry log::segfault   (rem::channel::Segfault    );
