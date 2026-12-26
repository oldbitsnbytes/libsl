////////////////////////////////////////////////////////////////////////////////////////////
//   Copyright (C) ...,2025,... by Serge Lussier
//   serge.lussier@oldbitsnbytes.club / lussier.serge@gmail.com
//   ----------------------------------------------------------------------------------
//   Unless otherwise specified, all Codes and files in this project is written
//   by the author and owned by the author (Serge Lussier), unless otherwise specified.
//   ----------------------------------------------------------------------------------
//   Copyrights from authors other than Serge Lussier also apply here.
//   Open source FREE licences also apply to the code from the author (Serge Lussier)
//   ----------------------------------------------------------------------------------
//   Usual GNU FREE GPL-1,2, MIT... or whatever -  apply to this project.
//   ----------------------------------------------------------------------------------
//   NOTE : All source code that I am the only author, I reserve for myself, the rights to
//   make it to restricted private license.
////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------
#pragma once

#include <sl/exports.h>
#include <sl/rem.h>
#include <cstddef>
#include <string>
#include <vector>

namespace sl {
class object {
    object* _parent{nullptr};

    CLASSNAME_START(object)
protected:
    std::string _id{"anon"}; ///< Expansive, but very useful for the development...
public:

    using iterator = std::vector<object*>::iterator;
    using const_iterator = std::vector<object*>::const_iterator;
    using list = std::vector<object*>;
    object() = default;
    virtual ~object();

    object(object const &) = delete;
    object &operator=(object const &) = delete;
    object(object &&) = delete;
    object &operator=(object &&) = delete;

    object(object* parent_object);
    object(object* parent_object, std::string name);

    virtual std::string serialize();
    /// Next sibling in the parent's children list, or nullptr.
    virtual object*  next();
    /// Previous sibling in the parent's children list, or nullptr.
    virtual object*  previous();
    /// Removes this object from its parent without deleting it.
    virtual rem::code detach();
    /// Attaches this object to another parent (detaches it from its current one first).
    /// Rejects cycles (attaching an ancestor under one of its descendants).
    virtual rem::code attach(object* new_parent);
    [[nodiscard]] std::string const& id() const noexcept { return _id; }

#pragma region links
    [[nodiscard]] object* parent_object() noexcept { return _parent; }
    [[nodiscard]] const object* parent_object() const noexcept { return _parent; }
    [[nodiscard]] object::list& children() noexcept { return _children; }
    [[nodiscard]] const object::list& children() const noexcept { return _children; }
    [[nodiscard]] std::size_t child_count() const noexcept { return _children.size(); }

    template<typename T=sl::object> T* parent();
    template<typename T=sl::object> const T* parent() const;
protected:

    /// Locates this object in its parent's children list.
    virtual object::iterator locate();
    object::list _children{};
#pragma endregion links
};
template<typename T> T* object::parent() { return dynamic_cast<T*>(_parent); }
template<typename T> const T* object::parent() const { return dynamic_cast<const T*>(_parent); }

} // namespace sl
