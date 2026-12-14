//
// Created by oldbitsnbytes (Serge Lussier)  on 29/11/2026.
//

#include <sl/object.h>
#include <sl/log.h>
namespace sl {
object::~object()
{
    auto _ = log::enter("Delete ");// std::cout << rem::this_location() << std::endl;
    log::info << "destructor->[" << _id << "]" << log::endl;
    for (auto *c:_children) { delete c; }
}


object::object(object *parent_object):_parent(parent_object)
{
    // std::cout << rem::this_location() << std::endl;
    if (_parent) {
        _parent->_children.push_back(this);
        _pos = --_parent->_children.end();
    }
}

object::object(object *parent_object, std::string name):_parent(parent_object), _id(std::move(name))
{
    // std::cout << rem::this_location() << std::endl;
    // std::cout << "constructor->[" << _id << "]" << std::endl;
    if (_parent) {
        _parent->_children.push_back(this);
        _pos = --_parent->_children.end();
        // std::cout << "parent id:[" << _parent->_id << "]" << std::endl;
        //return;
    }
    // std::cout << id() << " has no parent." << std::endl;
}


std::string object::serialize()
{
    return std::string("object serialization is not implemented for this class.") + class_name();
}

object* object::next()
{
    if (!_parent)
        return nullptr;

    if ( _pos == _parent->_children.end() ) { return nullptr; }
    auto i = _pos;
    ++i;
    return *i;
}

object* object::previous()
{
    if (!_parent)
        return nullptr;

    if ( _pos == parent()->_children.end() ) { return nullptr; }
    auto i = _pos;
    --i;
    return *i;
}

//
rem::code object::detach()
{
    if (!_parent)
        return rem::Rejected;

    if ( _pos == _parent->_children.end() )
        _pos = locate();
    if (_pos != _parent->_children.end())
        _parent->_children.erase(_pos);
    _pos = {};
    _parent = nullptr;
    //...
    return rem::Accepted;
}


object::iterator object::locate()
{
    return std::find(_children.begin(), _children.end(), this);
    //    return std::ranges::find(_children, this); >> c++23 ?
}


} // namespace sl;