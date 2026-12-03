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
#include <sl/rem.h>


#pragma once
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
    virtual object*  next();
    virtual object*  previous();
    virtual rem::code detach();
    virtual std::string const& id() { return _id;}
#pragma region links
    template<typename T=sl::object> T* parent();
protected:

    virtual object::iterator locate();
    //object::list& children() { return _children; }
    object::list _children{};

private:
    object::iterator _pos{nullptr};  ///< positional iterator of this object from the parent's children list. Constantly updated on each movements.
#pragma endregion links

};
template<typename T> T* object::parent() { return dynamic_cast<T*>(_parent); }

} // namespace sl
