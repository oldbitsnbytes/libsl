/******************************************************************************************
*   Copyright (C) ...,2025,... by Serge luxsier                                          *
*   serge.luxsier@oldbitsnbytes.club / luxsier.serge@gmail.com                           *
*   ----------------------------------------------------------------------------------   *
*   Unless otherwise specified, all Codes ands files in this project is written          *
*   by the author and owned by the auther (Serge luxsier), unless otherwise specified.   *
*   ----------------------------------------------------------------------------------   *
*   Copyrights from authors other than Serge luxsier also apply here.                    *
*   Open source FREE licences also apply To the Code from the author (Serge luxsier)     *
*   ----------------------------------------------------------------------------------   *
*   Usual GNU FREE GPL-1,2, MIT... or whatever -  apply to this project.                 *
*   ----------------------------------------------------------------------------------   *
*   NOTE : All code source that I am the only author, I reserve for myself, the rights to*
*   make it to restricted private license.                                               *
******************************************************************************************/




#pragma once

#include <sl/string.h>
#include <string_view>
#include <functional>
#include <stack>
#include <sl/components.h>


namespace sl::lang
{
/**
 * \class scanner
 * \brief A utility class for scanning and analyzing string input with support for numeric parsing, literals, and identifiers.
 */
struct   scanner
{

    using iterator=std::string_view::iterator;
    sl::string::list words{};

    iterator     begin{};
    iterator     end{};
    iterator     cursor{};
    std::string_view  d{};


public:

    struct  [[maybe_unused]] context
    {
        scanner::iterator begin{};
        scanner::iterator end{};
        scanner::iterator current{};
        //...
    };

    sl::string::location<std::string_view> location_data{};

    /**
     * \class numbers
     * \brief A class designed for handling and processing numeric data, providing functionalities to store, manipulate, and retrieve numerical information efficiently.
     */
    struct  [[maybe_unused]] numbers
    {
    private:
        scanner* scanner_ptr{nullptr};
    public:
        std::string_view segment{};

        enum class bases:char
        {
            Binary,
            Octal,
            Decimal,
            HexaDecimal,
            SciExpr
        }Base{scanner::numbers::bases::Decimal};

       sl::lang::type::value value_type{lang::type::i32_t};

        bool Real{false};
        template<typename T> T value();

        [[nodiscard]] std::string  type_name() const;
        //std::string  D{};
        context data{};


#pragma region remove_if_not_Needed
        // [[nodiscard]] bool is_i8()          const{return value_type == numbers::type::i8; }
        // [[nodiscard]] bool is_i16()         const{return value_type == numbers::type::i16; }
        // [[nodiscard]] bool IsI32()         const{return value_type == numbers::type::i32; }
        // [[nodiscard]] bool IsI64()         const{return value_type == numbers::type::i64; }
        // [[nodiscard]] bool IsU8()          const{return value_type == numbers::type::u8; }
        // [[nodiscard]] bool IsU16()         const{return value_type == numbers::type::u16; }
        // [[nodiscard]] bool IsU32()         const{return value_type == numbers::type::u32; }
        // [[nodiscard]] bool IsU64()         const{return value_type == numbers::type::u64; }
        // [[nodiscard]] bool IsF32()         const{return value_type == numbers::type::f32; }
        // [[nodiscard]] bool IsF64()         const{return value_type == numbers::type::f64; }
        // [[nodiscard]] bool IsF80()         const{return value_type == numbers::type::f80; }
        // [[nodiscard]] bool IsF128()        const{return value_type == numbers::type::f128; }
        // [[nodiscard]] bool IsReal()        const{return Real; }
        // [[nodiscard]] bool IsBinary()      const{return Base == numbers::bases::Binary; }
        // [[nodiscard]] bool IsOctal()       const{return Base == numbers::bases::Octal; }
        // [[nodiscard]] bool IsDecimal()     const{return Base == numbers::bases::Decimal; }
        // [[nodiscard]] bool IsHexadecimal() const{return Base == numbers::bases::HexaDecimal; }
#pragma endregion remove_if_not_needed

        [[nodiscard]] bool is_sci_expr() const{return Base == numbers::bases::SciExpr; }
        [[nodiscard]] bool is_integer() const
        {
            return !(is<type::f32_t>() && is<type::f64_t>() && is<type::f128_t>() // && is<type::f80_t>())
                                                                       &&
                   (is<type::i8_t>() || is<type::i16_t>() || is<type::i32_t>() || is<type::i64_t>()));
        }

        [[nodiscard]] bool is_natural() const{return is<type::u8_t>() || is<type::u16_t>() || is<type::u32_t>() || is<type::u64_t>(); }
        template<type::value T> [[nodiscard]] bool is() const;

        double num_value{.0l};
        void scale_value();

        scanner* numeric_scanner{scanner::numbers::scanner_ptr};

        scanner::iterator begin{};
        scanner::iterator end{};
        scanner::iterator cursor{};


        numbers()=default;
        explicit numbers(scanner& _scanner);
        numbers(scanner::numbers const& rhs);
        ~numbers()=default;

        rem::code operator()(); ///< Numeric Scan execution.
        rem::code scan_base2();
        rem::code scan_base8();
        rem::code scan_base10();
        rem::code scan_base16();


        using Result = std::pair<rem::code, scanner::numbers>;
    }; //TScanner::Numbers.

    scanner()=default;
    explicit scanner(const std::string& str);
    explicit scanner(const char* str);
    explicit scanner(const std::string_view& str);
    explicit scanner(const std::pair<const Integers::u8*, size_t>& u8Str );


    scanner& operator = (const std::string& str);
    scanner& operator = (const char* str);
    scanner& operator = (const std::string_view& str);
    scanner& operator = (const std::pair<const Integers::u8*, size_t>& u8Str );


    numbers::Result                 scan_num_expr();
    [[nodiscard]] std::pair<rem::code, std::string_view> scan_sym() const;
    [[nodiscard]] std::pair<rem::code, std::string_view> scan_utf8_symbol() const;
    [[nodiscard]] std::pair<rem::code, std::string_view> scan_literal() const;
    [[nodiscard]] std::pair<rem::code, std::string_view> scan_identifier() const;
    [[nodiscard]] std::pair<rem::code, sl::string::location<>> scan_seq(std::string_view seq);

    [[nodiscard]] bool empty() const { return cursor == end;}
    std::pair<rem::code, std::string_view> scan(const std::function<rem::code(scanner&)>& scan_function);

    iterator  operator ()() const;
    scanner::iterator operator *() const { return cursor;};
    ~scanner()=default;

    bool skip_ws();

    sl::string::location<std::string_view>& sync();
    rem::code seek(std::size_t offset);
    rem::code step(std::size_t offset);
    void reset();
    bool operator ++();
    bool operator ++(int);
    bool operator --();
    bool operator --(int);

    [[nodiscard]] std::pair<std::string,std::string>  mark() const;

    void               debug_out() const;
    void               push();
    void               pop();
    [[nodiscard]] bool eof() const;
    bool has_text() const;


private:
    std::stack<scanner::iterator> it_stack{}; ///< saved Cursor positions.

};
}

#include <sl/scanner.i.h>
