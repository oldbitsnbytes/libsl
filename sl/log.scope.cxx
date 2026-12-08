//
// Created by bretzelus on 04/12/2026.
//

#include <sl/log.h>
#include <sl/border_glyphes_set.h>

log::scope::scope(scope* parent_bloc_, std::string_view title_, std::source_location&& location_): _parent(parent_bloc_), _title{title_}, _location(std::move(location_))
{
    if (_parent) {
        _depth = _parent->_depth + 1;
        log::_current_scope = this;
    }
}


rem::code log::scope::indent(std::string &txt)
{
    if (!_depth)
        return rem::Rejected;
    txt.insert(txt.begin(), _indentation_width, ' ');
    return rem::Accepted;
}




log::scope::~scope() {
    // CRUCIAL : On ne doit mettre à jour le pointeur global
    // QUE si cet objet est bien le scope actuel.
    if (log::_current_scope == this) {
        if (_parent) {
            log::_current_scope = _parent;
        } else {
            log::_current_scope = &log::_root_scope;
        }
    }
}


/*!
 * @brief Generates in-place std::source_location expression.
 * @param loc
 * @return std::string containing formatted text about the function signature(stripped long format), line number and column number.
 */
std::string log::scope::location() const {
    sl::string text;
    sl::string file_location = _location.file_name();

    sl::string::token::list tokens{};
    auto count = file_location.tokenize(tokens,false,"/");

    if (count) {
        auto [FileIcon, FileColors] = function_attributes(rem::Fn::File);
        //text << " " <<  FileColors << FileIcon << *words.back();
        // text << color::White<< "file:" << FileColors << FileIcon << std::format(" {:<20s}",*tokens.back()) << color::R;
        text << color::White<< "file:" << FileColors << *tokens.back() << color::R;
    }

    auto [LineIcon, LineColors] = function_attributes(rem::Fn::Line);
    //text << color::R << ' ' << LineColors << LineIcon  << ' ' << std::format("{:<4d}",loc.line());
    text << color::White << " Line #" << LineColors << _location.line();
    auto [FunctionIcon, FunctionColors] = function_attributes(rem::Fn::F);
    text <<  " " << FunctionColors << FunctionIcon << color::White << ':' << FunctionColors << rem::clean_pretty_function(_location.function_name()) << color::R;
    return *text;
}

log::scope & log::scope::operator<<(log::ctrl c)
{
    (void)location();
    return *this;
}


std::string log::scope::debug_details() const
{
    sl::string txt;
    txt << sl::border_glyphes_set::TopLeft << '\n';
    txt << sl::border_glyphes_set::Vertical << '[' << _title << "]\n";
    txt << sl::border_glyphes_set::Vertical << ' ' << "width   : " << _depth*_indentation_width << '\n';
    txt << sl::border_glyphes_set::BottomLeft << '\n';
    return *txt;
}
