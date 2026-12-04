//
// Created by bretzelus on 2026-07-01.
//

#include <sl/log.h>

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;
log::file*  log::out_file{nullptr};
log* log::book{nullptr};

log::log(std::string log_filename) {
    if (!log::book) {
        log::book = this;
        log::out_file = new log::file(std::move(log_filename));
    }
}

log::~log() {
    if (log::book == this) {
        log::book = nullptr;
        delete log::out_file;
    }
}


namespace {log::fnb root_subject(nullptr, "root-bloc");}
log::fnb* log::_current_fnb{&root_subject};


log::fnb::fnb(fnb *parent_bloc_, std::string_view title_): sl::object(parent_bloc_,title_.data())
{
    _depth = parent_bloc_ ? parent_bloc_->_depth + 1 : 0;
}

log::wrap::~wrap()
{
    std::cout << "log::wrap::~wrap() -> " << _fnb << std::endl;
    std::cout << _fnb->details() << std::endl;
    if (auto p = _fnb->parent<log::fnb>(); p) {
        log::_current_fnb = p;
        std::cout << "~fnb() back to parent bloc -> " << log::_current_fnb->id() << std::endl;
    }
    else {
        log::_current_fnb = &root_subject; ///< make sure _current_fnb is set.
        std::cout << "~fnb() -> " << log::_current_fnb->id()  << std::endl;
        if (_fnb != &root_subject) {
            _fnb->detach(); ///< Bypass object::~object to prevent double free; in the future.
            delete _fnb; ///< if children are still alive, then just too bad now they're deleted.
        }
    }
}

log::fnb::~fnb()
{
    // std::cout << "~fnb() -> " << id() << std::endl;
    // std::cout << " check " << id() << " -> has parent? " << (parent<log::fnb>() ? "true" : "false") << std::endl;
    //
    // if (parent<log::fnb>()) {
    //
    //     return;
    // }
    // std::cout << "~fnb() -> Log ends. no root-bloc." << std::endl;
}

rem::code log::fnb::indent(std::string &txt)
{
    if (!_depth)
        return rem::Rejected;

    txt.insert(0, _depth * _indentation_width, ' ');
    return rem::Done;
}


std::string const & log::fnb::title() { return id();}

std::string log::fnb::details()
{
    std::string text="        fnb details     \n";
              text +="-------------------------\n";
    text += "id    [" + id() + "]\n";
    text += "depth [" + std::to_string(_depth) + "]\n";
    text += "width [" + std::to_string(_depth * _indentation_width) + "]\n";
    text+="-------------------------\n";
    text+="   fnb details end    \n";
    return text;
}

log::fnb* log::current_fnb() { return log::_current_fnb; }

log::wrap log::begin(std::source_location &&loc)
{
    // std::cout << rem::this_location() << std::endl;
    // std::cout << "check log::current_fnb()-> [" << log::current_fnb()->id() << "]" << std::endl;
    auto* bloc= new log::fnb(log::current_fnb(), rem::this_location(std::move(loc)));
    // std::cout << "new bloc classname " << bloc->class_name() << std::endl;
    // std::cout << "details :\n";
    // std::cout << bloc->details() << std::endl;
    return {bloc};
}

std::mutex log::entry::ent_mtx{};

/**
 * Stops the worker associated with the log instance and closes the associated output file.
 *
 * This method ensures that if the output file is open, the worker is stopped, joined, and the
 * file is properly closed. If the output file is not open, the method returns a Rejected code
 * without performing any operations.
 *
 * @note Never-ever call this method within the own log::file::run thread! duh!!
 * @return rem::code - Returns rem::Accepted if the worker was stopped and the output file was
 *                     successfully closed. Returns rem::Rejected if the output file was not open.
 */
rem::code log::stop() {
    if (!log::out_file->is_open)
        return rem::Rejected;
    //std::cout << "log::stop : [" << rem::Accepted << "]." << std::endl;
    log::out_file->stop_worker();
    log::out_file->worker.join();
    close();
    return rem::Accepted;
}

rem::code log::open(std::ios_base::openmode a_mode) {

    std::lock_guard<std::mutex> lock(log::entry::ent_mtx);
    if (log::out_file->is_open)
        return rem::Rejected;
    log::out_file->mode = a_mode;
    if (!log::out_file->open())
        return rem::Failed;


    // tux::string ouverture = tux::string::now("%A le %d %B %Y, %H:%M:%S");
    // log::info <<  ouverture <<  " : [" <<  rem::Accepted <<  "]." << log::push;
    return rem::Accepted;
}

rem::code log::close() {
    if (!log::out_file->is_open) {
        //std::cout << "log::close : [" << rem::Rejected << "]." << std::endl;
        return rem::Rejected;
    }
    log::out_file->close();
    //std::cout << "log::close : [" << rem::Accepted << "]." << std::endl;

    return rem::Accepted;
}





const char * log::exception::what() const noexcept {
    if(!_log_.text.empty()) _msg_ = *_log_.text;
    else _msg_ = "Exception message is empty";
    return _msg_.c_str();
}

log::exception log::exception::operator[](const log::entry &el) {
    _log_ = el;
    return *this;
}





// --------------------------------------------------
