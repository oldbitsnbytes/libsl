//
// Created by bretzelus on 04/12/2026.
//

#include <sl/log.h>
#include <sl/border_glyphes_set.h>

log::scope::scope(scope* parent_bloc_, std::string_view title_): _parent(parent_bloc_), _title{title_}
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


/*!
 * @brief Build the decorated text of the title.
 *
 * @note This version just returns the title string.
 * @return std::tring title.
 */
std::string const & log::scope::title() const
{
    return _title;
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
