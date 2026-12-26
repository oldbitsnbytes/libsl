//
// Created by oldbitsnbytes (Serge Lussier)  on 29/11/2026.
//

#include <sl/object.h>
#include <sl/log.h>
#include <algorithm>
#include <utility>

namespace sl {

object::~object()
{
    auto _ = log::enter("Delete");
    log::info << "destructor->[" << _id << "]" << log::endl;

    if (_parent) {
        detach();
    }

    // Move the children out first so a child destructor cannot mutate the list
    // while we are iterating over it.
    auto children = std::move(_children);
    _children.clear();
    for (auto* child : children) {
        if (!child) {
            continue;
        }
        child->_parent = nullptr;
        delete child;
    }
}

object::object(object* parent_object) : _parent(parent_object)
{
    if (_parent) {
        _parent->_children.push_back(this);
    }
}

object::object(object* parent_object, std::string name) : _parent(parent_object), _id(std::move(name))
{
    if (_parent) {
        _parent->_children.push_back(this);
    }
}

std::string object::serialize()
{
    return std::string("object serialization is not implemented for this class.") + class_name();
}

object* object::next()
{
    if (!_parent) {
        return nullptr;
    }

    auto& siblings = _parent->_children;
    auto it = std::find(siblings.begin(), siblings.end(), this);
    if (it == siblings.end()) {
        return nullptr;
    }
    ++it;
    return it == siblings.end() ? nullptr : *it;
}

object* object::previous()
{
    if (!_parent) {
        return nullptr;
    }

    auto& siblings = _parent->_children;
    auto it = std::find(siblings.begin(), siblings.end(), this);
    if (it == siblings.end() || it == siblings.begin()) {
        return nullptr;
    }
    --it;
    return *it;
}

rem::code object::detach()
{
    if (!_parent) {
        return rem::code::Rejected;
    }

    auto* old_parent = _parent;
    auto& siblings = old_parent->_children;
    const auto it = std::find(siblings.begin(), siblings.end(), this);
    if (it == siblings.end()) {
        _parent = nullptr;
        return rem::code::Rejected;
    }

    siblings.erase(it);
    _parent = nullptr;
    return rem::code::Accepted;
}

object::iterator object::locate()
{
    if (!_parent) {
        return {};
    }
    return std::find(_parent->_children.begin(), _parent->_children.end(), this);
}

rem::code object::attach(object* new_parent)
{
    if (new_parent == _parent) {
        return _parent ? rem::code::Ok : rem::code::Rejected;
    }

    // Reject cycles: the new parent must not be this object or one of its descendants.
    for (const object* ancestor = new_parent; ancestor; ancestor = ancestor->_parent) {
        if (ancestor == this) {
            return rem::code::Rejected;
        }
    }

    if (_parent) {
        auto& siblings = _parent->_children;
        const auto it = std::find(siblings.begin(), siblings.end(), this);
        if (it != siblings.end()) {
            siblings.erase(it);
        }
    }

    _parent = new_parent;
    if (_parent) {
        _parent->_children.push_back(this);
    }
    return rem::code::Accepted;
}

} // namespace sl
