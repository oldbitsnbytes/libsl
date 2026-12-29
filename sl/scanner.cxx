#include <charconv>
#include <cstdint>
#include <map>
#include <sl/scanner.h>
#include <sl/log.h>
#include <system_error>
namespace sl::lang
{

namespace
{

rem::code parse_digits(const sl::string& buf, int base, std::uint64_t& value)
{
    value = 0;
    const std::string digits = *buf;
    if (digits.empty())
        return rem::Rejected;

    const char* first = digits.data();
    const char* last = first + digits.size();
    const auto [ptr, ec] = std::from_chars(first, last, value, base);

    if (ec == std::errc::invalid_argument)
        return rem::Invalid;
    if (ec == std::errc::result_out_of_range)
        return rem::Overflow;
    if (ptr != last)
        return rem::Invalid;
    return rem::Accepted;
}

} // namespace



/**
 * Constructs a `Scanner` widget from a given string.
 * Initializes the internal string view and sets iterators for traversal.
 *
 * @param str The input string to be scanned.
 * @return None
 */
scanner::scanner(const std::string& str): d(str)
{
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
}


/**
 * Constructs a `Scanner` widget from a given C-style string.
 * Initializes the internal string view and sets iterators for traversal.
 *
 * @param str The input C-style string to be scanned.
 * @return None
 */
scanner::scanner(const char* str): d(str)
{
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
}


/**
 * Constructs a `Scanner` widget from a given string view.
 * Initializes the internal string view and sets iterators for traversal.
 *
 * @param str The input string view to be scanned.
 * @return None
 */
scanner::scanner(const std::string_view&str): d(str)
{
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
    location_data.begin =location_data.end = str.begin();
}



scanner::scanner(const std::pair<const Integers::u8*, size_t>& u8str)
{
    d = std::string_view(reinterpret_cast<const char*>(u8str.first), u8str.second);
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
    location_data.begin =location_data.end = d.begin();
}


/**
 * Assigns a new string to the `Scanner` widget and updates its internal iterators.
 *
 * @param str The new string to be assigned to the `Scanner` object.
 * @return A reference to the updated `Scanner` object.
 */
scanner & scanner::operator=(const std::string &str)
{
    d = str;
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
    location_data.begin = location_data.end =cursor; // msvc: breaks here.
    return *this;
}


/**
 * Assigns a new character sequence to the `Scanner` widget.
 * Updates the internal string view and resets the iterators for traversal.
 *
 * @param str A pointer to the new character sequence to be assigned.
 * @return A reference to the updated `Scanner` object.
 */
scanner & scanner::operator=(const char *str)
{
    d = str;
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
    location_data.begin = location_data.end =cursor;// msvc: breaks here.
    return *this;
}


/**
 * Assigns a new string view to the `Scanner` widget.
 * Updates the internal Data, iterators, and Cursor position
 * based on the newly assigned string view.
 *
 * @param str The new string view to be assigned.
 * @return A reference to the updated `Scanner` object.
 */
scanner & scanner::operator=(const std::string_view &str)
{
    d = str;
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
    location_data.begin = location_data.end = cursor;

    return *this;
}

scanner& scanner::operator=(const std::pair<const Integers::u8*, size_t>& u8str)
{
    d = std::string_view(reinterpret_cast<const char*>(u8str.first), u8str.second);
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
    location_data.begin = location_data.end =cursor;
    return *this;
}


/**
 * Scans the input for numeric Data at the current position of the Scanner.
 * Attempts to parse numeric values using the `Numbers` widget and evaluates
 * the result of the Scan for validity.
 *
 * @return A `Scanner::result` object containing:
 *         - `rem::Accepted` and the associated `numeric_data` if numeric literal sequence was effectively scanned.
 *         - `rem::Rejected` and an empty `numeric_data` if the sequence was not a numerical expression.
 */
scanner::numbers::Result scanner::scan_num_expr()
{
    auto _ = log::enter("testing log::scope:");
    log::debug << "scanning numeric expression" << log::eol;
    scanner::numbers data(*this);
    const rem::code R = data();
    if (R == rem::Accepted)
    {
        log::debug << "sync'ing" << log::eol;
        sync();
        return {rem::Ready, data};
    }
    if (R == rem::Rejected || R == rem::Empty)
        return {rem::Rejected, {}};
    return {R, {}};
}


/**
 * Scans and determines whether the next character in the input is a recognized symbol.
 * Symbols are checked against a predefined set of default separators.
 *
 * @return A pair consisting of:
 * - `rem::Accepted` and the recognized symbol if it matches a symbol in the default set.
 * - `rem::Rejected` and the string "Not a symbol" if no match is found.
 */
std::pair<rem::code, std::string_view> scanner::scan_sym() const
{
    if (const auto sym = std::string_view((*this)(),1); std::string(sl::string::default_separators).contains(sym.data()))
        return {rem::Ready,sym};
    return {rem::Rejected,"Not a symbol"};
}


std::pair<rem::code, std::string_view> scanner::scan_utf8_symbol() const
{
    if (cursor == end) return {rem::Rejected, {}};

    const auto first = static_cast<unsigned char>(*cursor);
    // ASCII characters are not multi-byte UTF-8 symbols.
    if ((first & 0x80) == 0) return {rem::Rejected, {}};

    std::size_t length = 0;
    if ((first & 0xE0) == 0xC0) length = 2;
    else if ((first & 0xF0) == 0xE0) length = 3;
    else if ((first & 0xF8) == 0xF0) length = 4;
    else return {rem::Rejected, {}};

    if (static_cast<std::size_t>(end - cursor) < length)
        return {rem::Rejected, {}};

    for (std::size_t i = 1; i < length; ++i)
    {
        if ((static_cast<unsigned char>(cursor[i]) & 0xC0) != 0x80)
            return {rem::Rejected, {}};
    }

    return {rem::Ready, std::string_view(cursor, length)};
}

/**
 * Scans for a literal string enclosed in single or double quotes at the current Cursor position.
 * Detects whether the input starts with a valid quote character and attempts to loTuxe the closing
 * quote, handling escaped characters if present.
 *
 * @return A `std::pair` containing:
 *         - `rem::Accepted` and a valid `std::string_view` when a complete quoted literal is found.
 *         - `rem::Rejected` and an empty `std::string_view` if the literal is incomplete or not detected.
 *
 * @note Cannot scan for encoded escaped sequences such as ansi's CSI sequences.
 */
std::pair<rem::code, std::string_view> scanner::scan_literal() const
{

    auto cc = cursor;
    if ((*cc != '"') && (*cc != '\'')) return {rem::Rejected, {}};
    auto q = *cc; // save the quote char.
    cc++;
    do
    {
        if (*cc == '\\') { ++cc; ++cc; }
        if (*cc == q)
            return {rem::Ready, std::string_view(cursor, cc-cursor+1)};
        ++cc;
    }while (cc != end);
    return {rem::Rejected, {}};
}


/**
 * Scans the input string for a valid identifier starting at the current Cursor position.
 * An identifier is defined as a sequence beginning with an alphabetic character and
 * followed by alphanumeric characters.
 *
 * @return A pair where the first element is a `rem::code` status indiTuxing whether the
 *         scan was Accepted or Rejected, and the second element is a `std::string_view`
 *         representing the identified string if Accepted, or an empty view otherwise.
 */
std::pair<rem::code, std::string_view> scanner::scan_identifier() const
{
    auto cc = cursor;
    if (!isalpha(*cc)) return {rem::Rejected, {}};
    do
    {
        if ((!isalnum(*cc)) && (*cc != '_')) return {rem::Ready, std::string_view(cursor, cc-cursor)};
        ++cc;
    }while (cc <= end);
    auto seq = std::string_view(cursor, cc-cursor);
    return {rem::Ready, seq};
}


/**
 * Scans the string using the provided scanning function.
 * Executes the supplied scanning function to determine the result
 * and returns an appropriate status code along with a processed
 * substring view. Logs an error if the scanning function is null.
 *
 * @param scan_function A callable scanning function that operates on the `Scanner` object.
 *                       The function should accept a reference to the `Scanner` instance
 *                       and return a `rem::code` result indiTuxing the scan status.
 * @return A `std::pair` where the first element is a `rem::code` status code
 *         indiTuxing the result of the scan, and the second element is
 *         a `std::string_view` that represents the processed substring.
 */
std::pair<rem::code, std::string_view> scanner::scan(const std::function<rem::code(scanner &)>& scan_function)
{
    const auto cc = cursor;
    if (scan_function)
    {
        if(auto R = scan_function(*this); !R)
        {
            // log::status << rem::this_location() << R << log::eol;
            return {R,{}};
        }
    }
    else
    {
        // log::error << "scanner function cannot be null." << log::eol;
        return {rem::NullPtr, {}};
    }

    return {rem::Ready, std::string_view(cc, cursor-cc)};

}

scanner::iterator  scanner::operator()() const { return cursor; }


/**
 * Skips over any whitespace characters in the scanned string.
 * Updates the Cursor position and tracks changes in line and column number.
 *
 * @return True if there are characters remaining in the string after skipping whitespace, otherwise false.
 */
bool scanner::skip_ws()
{
    auto cc = cursor;
    if (cc == end) return false;
    while ((cc < end) && isspace(*cc))
    {
        switch (*cc)
        {
            case '\n':
                ++cc;
                if (*cc == '\r') ++cc;
                location_data.line++;
                location_data.column = 1;
                break;
            case '\r':
                ++cc;
                if (*cc == '\n') ++cc;
                location_data.line++;
                location_data.column = 1;
                break;
            default:
                ++cc;
                location_data.column++;
                break;
        }
    }
    cursor = cc;
    location_data.offset = cursor - begin;
    return cursor < end;
}

/**
 * Synchronizes the current state of the Scanner's Location widget with the position of the Cursor.
 * Updates the line, column, and offset values based on the position of the Cursor within the scanned range.
 *
 * @return A reference to the updated Location object.
 */
sl::string::location<std::string_view> & scanner::sync()
{
    auto cc = begin;
    location_data.line = location_data.column = 1;
    while ((cc != end) && (cc < cursor))
    {
        switch (*cc)
        {
            case '\n':
                ++cc;
                if (*cc == '\r') ++cc;
                location_data.line++;
                location_data.column = 1;
                break;
            case '\r':
                ++cc;
                if (*cc == '\n') ++cc;
                location_data.line++;
                location_data.column = 1;
                break;
                // case '\t':
                //     location.column += 4; // go figure out how many spaces this 'tab character' is from here! ...
                //     ++cc;
                //     break;
            default:
                ++cc;
                location_data.column++;
                break;
        }
    }
    location_data.offset = cursor - begin;
    return location_data;
}


/**
 * Seeks the Cursor of the `Scanner` widget to a new position relative to its current position.
 * Adjusts the internal Cursor by the provided offset if it is within the valid range.
 * Syncs the internal status after moving the Cursor.
 *
 * @param offset The number of characters to move the Cursor forward.
 * @return `rem::Done` if the seek operation is successful.
 *         `rem::Rejected` if the requested offset exceeds the valid range.
 */
rem::code scanner::seek(std::size_t offset)
{
    if (offset > end - cursor) return rem::Rejected;
    cursor += offset;
    (void)sync();

    return rem::Done;
}


/**
 * Advances the internal Cursor by a specified offset.
 * Ensures the Cursor does not surpass the End of the string and synchronizes state afterwards.
 *
 * @param offset The number of positions to move the Cursor forward.
 * @return A status code indiTuxing the operation's completion.
 */
rem::code scanner::step(std::size_t offset)
{
    auto _ = log::enter("stepping");

    cursor += offset;
    if (cursor > end) {
        cursor = end;
        return rem::Eof;
    }
    (void)sync();
    return rem::Ready;
}

void scanner::reset()
{
    begin   = d.begin();
    end     = d.end();
    cursor  = begin;
    location_data.begin = location_data.end =cursor;
    location_data.line = location_data.column = 1;
    location_data.offset = 0;
}


/**
 * Advances the `Scanner`'s Cursor to the next position in the string.
 * Ensures synchronization after moving the Cursor.
 *
 * @return True if the Cursor was successfully advanced, false if it reached the End.
 */
bool scanner::operator++()
{
    if (cursor == end) return false;
    cursor++;
    //(void)Sync();
    return true;
}


bool scanner::operator++(int)
{
    if (cursor == end) return false;
    cursor++;
    //(void)Sync();
    return true;
}


bool scanner::operator--()
{
    if (cursor == begin) return false;
    cursor--;
    //(void)Sync();
    return true;
}


bool scanner::operator--(int)
{
    if (cursor == begin) return false;
    cursor--;
    //(void)Sync();
    return true;

}


/**
 * Marks the current Cursor position within the scanned string.
 * Constructs a visual representation of the current line containing the Cursor,
 * along with an indiTuxor pointing to the exact position of the Cursor.
 *
 * @return A `strwb` object representing the marked line with a Cursor pointer.
 */
std::pair<std::string,std::string> scanner::mark() const
{
    std::string_view line;
    sl::string      text;
    auto             cc = cursor;
    while ((cc > begin) && (*cc != '\n') && (*cc != '\r')) --cc;
    if (*cc =='\n' || *cc =='\r') cc++;
    auto line_start = cc;
    cc = cursor;
    while ((cc < end) && (*cc != '\n') && (*cc != '\r')) ++cc;
    line = {line_start, static_cast<size_t>(cc-line_start)};
    long unsigned int len = static_cast<int>(cursor - line_start);
    if (len < 0) return {"",""};
    std::string spc;
    spc.insert(0,len,' ');

    return {line.data(),std::move(spc)};
}


/**
 * Outputs debug information to a leaf log file.
 * Provides detailed information about the current state of the `Scanner`
 * widget, including its line, column, and offset, and writes it to the
 * specified leaf log handle.
 *
 * @return None
 */
void scanner::debug_out() const
{
    // auto log = log::debug;
    // log << "--------------------------------------" << log::eol;
    // log << "  line  : " << location_data.line << log::eol;
    // log << "  column: " << location_data.column << log::eol;
    // log << "  offset: " << location_data.offset << log::eol;
    // log << "--------------------------------------" << log::eol << mark() << log::eol;
}


void scanner::push()
{
    it_stack.push(cursor);
}


void scanner::pop()
{
    if (!it_stack.empty())
        cursor = it_stack.top();
    it_stack.pop();
}


bool scanner::eof() const
{
    return cursor >= end;
}


bool scanner::has_text() const
{
    return !d.empty();
}


/////////////------------------------------------ Numeric scanners ----------------------------------------------------
#pragma region numeric_scanners


scanner::numbers::numbers(scanner::numbers const &rhs)
{
    segment = rhs.segment;
    num_value = rhs.num_value;
    Base = rhs.Base;
    value_type = rhs.value_type;
    num_value = rhs.num_value;
}


std::string scanner::numbers::type_name() const
{
    return lang::component::type_name(value_type);
}


/**
 * Determines and assigns the appropriate size type for a given numeric value.
 * This method evaluates the range of `_Value` and sets the `SizeType`
 * member variable accordingly, representing the numeric type as one of the
 * enumerations in `SizeTypeEnums`.
 *
 * The ranges assessed include signed and unsigned 8-bit, 16-bit, 32-bit,
 * and 64-bit values based on the `_Value`. If `_Value` is less than 0.0,
 * it is treated as signed; otherwise, it is treated as unsigned.
 *
 * @return None
 */
void scanner::numbers::scale_value()
{
    // Signed Integer:
    // -------------------------------------------------------------------------------
    // 8bits:
    if((num_value >=-128) && (num_value <=127))
    {
        value_type = type::i8_t;
        return;
    }
    if((num_value >= 128) && (num_value <=255))
    {
        value_type = type::u8_t;
        return;
    }
    if((num_value >= -32768) && (num_value <= 32767))
    {
        value_type = type::i16_t;
        return;
    }
    if((num_value >=32768) && (num_value <= 65565))
    {
        value_type = type::i16_t;
        return;
    }
    if((num_value >= -2147483648) && (num_value <= 2147483647))
    {
        value_type = type::i32_t;
        return;
    }
    if((num_value >= 0x10000) && (num_value <= 4294967295))
    {
        value_type = type::u32_t;
        return;
    }

    if(num_value < 0.0)
        value_type = type::i64_t;
    else
        value_type = type::u64_t;
}


/**
 * Constructs a `Numbers` widget from a given `Scanner` instance.
 * Initializes the iterators for numeric scanning to match the current Cursor of the given Scanner.
 *
 * @param _scanner The `Scanner` instance to associate with the numeric data.
 * @return None
 */
scanner::numbers::numbers(scanner&_scanner):scanner_ptr(&_scanner)
{
    log::debug << "state:" << log::eol;
    auto [l,s] = _scanner.mark();
    log::write << l << log::eol;
    log::write << s << log::eol;
    begin = cursor = scanner_ptr->cursor;
    end = scanner_ptr->end;
}



/**
 * Executes the numeric Scan operation associated with the `Numbers` widget.
 *
 * @return A `rem::code` enumeration value indiTuxing the status of the numeric scan.
 */
rem::code scanner::numbers::operator()()
{
    auto _  = log::enter("Performing scan :");
    if (cursor == end) return rem::Empty;

    if (const rem::code R = scan_base16(); R != rem::Rejected)
        return R;
    if (const rem::code R = scan_base2(); R != rem::Rejected)
        return R;
    if (const rem::code R = scan_base8(); R != rem::Rejected)
        return R;
    if (const rem::code R = scan_base10(); R != rem::Rejected)
        return R;

    return rem::Rejected;
}


/**
 * Parses a binary (base-2) numeric sequence from the current Cursor position.
 * Reads sequences such as "0b1101" or similar binary representations, validates
 * the format, and computes the corresponding numerical value. Handles separators ('\'')
 * within the sequence but rejects invalid formats or characters.
 *
 * @return rem::Accepted if the binary sequence is successfully parsed and validated.
 *         rem::Rejected if the input does not conform to the expected format or encounters invalid characters.
 */
rem::code scanner::numbers::scan_base2()
{
    // 0b11010101010101010101010101010101010                            --> Parse all
    // 0b1101'0101'01010101'''''''0101'0101'0101'0101'0100'1010     --> Parse all
    // 0b1101 0101 0101 0101 0101 0101 0101 0101 0100'1010          --> Parse : 0b1101
    // 11010101'01010101'01010101'01010101'01001010B                --> Parse : Rejected ( not handling suffix )
    // 11010101 01010101 01010101 01010101 01001010                 --> Parse :  [base 10] == 11'010'101


    auto a = cursor;
    sl::string buf;
    Base = bases::Binary;

    if (a == end)
        return rem::Rejected;

    if (std::toupper(static_cast<unsigned char>(*a)) == 'B')
        ++a;
    else if (*a == '0')
    {
        ++a;
        if (a == end || std::toupper(static_cast<unsigned char>(*a)) != 'B')
            return rem::Rejected;
        ++a;
    }
    else
        return rem::Rejected;

    if (a == cursor)
        return rem::Rejected;

    for (;;)
    {
        if (a != end && *a == '\'') ++a;
        if (a == end || !std::isdigit(static_cast<unsigned char>(*a)))
            return rem::Rejected;

        while ((a != end) && std::isdigit(static_cast<unsigned char>(*a)))
        {
            if (*a >= '2')
                return rem::Rejected;

            buf << *a++;
        }
        if ((a != end) && *a == '\'')
        {
            ++a;
            continue;
        }
        break;
    }

    if ((a == cursor) || (buf.empty())) return rem::Rejected;// duh!!!

    segment = {cursor, a};
    std::uint64_t value{};
    const rem::code R = parse_digits(buf, 2, value);
    if (R != rem::Accepted)
        return R;
    num_value = static_cast<double>(value);
    Base = bases::Binary;
    scale_value();
    return rem::Accepted;
}


/**
 * Scans the current string for an octal (base-8) numeric value.
 * It checks for valid octal prefixes and processes digits within the range 0-7.
 * Supports apostrophes as separators within the number. If the input is invalid,
 * the Scan is Rejected.
 *
 * @return A value of type `rem::code`, indiTuxing whether the scan was Accepted or Rejected.
 */
rem::code scanner::numbers::scan_base8()
{
    //rem::debug() << rem::fn::func;
    auto a = cursor;
    sl::string buf;
    Base = scanner::numbers::bases::Octal;
    if (a == end)
        return rem::Rejected;
    if(std::string_view prefixes = "ooq@&"; prefixes.find(*a) != std::string_view::npos )
        a++;
    else
    {
        //rem::write() << " base 8 :Rejected @prefix '" << color::yellow << *a << color::reset << "'.";
        return rem::Rejected;
    }

    loop8:
    //Rem::Debug() << "loop8: a on '" << Color::Yellow << *a << Color::Reset << '\'';
    while((a != end) && std::isdigit(static_cast<unsigned char>(*a)) && (*a <= '7'))
    {
        buf << *a++;
        //rem::debug() << " pushed digit'" <<  color::yellow << *(a-1) << color::reset << "' into the buffer. next:'" << color::yellow << *a << color::reset << "'";
    }
    if((a != end) && (*a == '\''))
    {
        ++a;
        goto loop8;
    }
    //rem::debug() << "octal loop exit: a on '" << color::yellow << *a << color::reset << '\'';

    if(((a != end) && std::isdigit(static_cast<unsigned char>(*a)) && (*a >= '7')) || (a==cursor))
        return rem::Rejected;

    //--a;
    //rem::debug() << "base8: a on '" << color::yellow << *a << color::reset << "' - buffer: [" << color::yellow << buf << color::reset << "]";
    if(buf.empty()) return rem::Rejected;
    segment = {begin, a};
    std::uint64_t value{};
    const rem::code R = parse_digits(buf, 8, value);
    if (R != rem::Accepted)
        return R;
    num_value = static_cast<double>(value);
    Base = scanner::numbers::bases::Octal;
    scale_value();
    return rem::Accepted;
}


/**
 * Scans and processes a base-10 numeric sequence from the current Cursor position.
 * This method identifies and validates decimal or real number formats while handling
 * special cases such as separators or multiple decimal points. The processed value
 * is stored and Tuxegorized based on its type (integer or floating-point).
 *
 * @return `rem::Accepted` if the sequence is successfully processed and valid,
 *         `rem::Rejected` if the sequence fails validation.
 */
rem::code scanner::numbers::scan_base10()
{

    auto a = cursor;
    Base = scanner::numbers::bases::Decimal;

    sl::string buf;
    //if((*a == '.') || (*a == ','))
    if(*a == '.')
    {
        Real = true;
        buf << '.'; // force '.' for convertion using strwb >> ;
        ++a;
    }

    if(*a == '\'') ++a;

    if(!std::isdigit(*a) ){
        //auto l = Status(); l << " base 10 :Rejected @prefix '" << color::yellow << *a << color::reset << "'." << l;
        return rem::Rejected;
    }


    while((a != end) && std::isdigit(*a))
    {
        //rem::debug() << "while loop: a on '" << color::yellow << *a << color::reset << '\'';
        buf << *a++;
        //rem::debug() << "next to digit: a on '" << color::yellow << *a << color::reset << '\'';
        if(*a == '\''){++a; continue; }
        if((*a == '.'))// || (*a == ','))
        {
            if(Real)
            {
                //rem::status() << " Rejected on '" << color::yellow << *a << color::reset << "' - real flag already set.";
                return rem::Rejected;
            }
            Real = true;
            buf << '.';
            ++a;
            //continue;
        }
        //rem::debug() << "bottom while loop: a on '" << color::yellow << *a << color::reset << '\'';
    }
    //rem::debug() << "a on '" << color::yellow << *a << color::reset << '\'';
    if(a == cursor)
        return rem::Rejected;


    segment = {cursor, a};
    Base = scanner::numbers::bases::Decimal;

    buf >> num_value;
    if(!Real)
        scale_value();
    else
        value_type = type::f32_t;

    // -- Sous réserve :
    scanner_ptr->location_data.offset = a - scanner_ptr->begin;
    scanner_ptr->location_data.begin = cursor;
    scanner_ptr->location_data.end = a;
    scanner_ptr->location_data.length = a - cursor + 1; // or seq.length();
    //---------------------------------------
    return rem::Accepted;
}


/**
 * Scans a sequence of characters starting from the Cursor and interprets it as a hexadecimal number.
 * Updates internal state variables, including the base, sequence range, and parsed value, upon successful detection.
 * Rejects the input if it does not conform to valid hexadecimal format.
 *
 * @return `rem::Accepted` if the scan successfully interprets a hexadecimal number, otherwise `rem::Rejected`.
 */
rem::code scanner::numbers::scan_base16()
{
    //rem::debug() << " base 2,8 Rejected - then:";
    auto a = cursor;
    sl::string buf;
    Base = scanner::numbers::bases::HexaDecimal;
    // do not want to add '$'
    if (a == end)
        return rem::Rejected;
    if (*a == '0')
    {
        ++a;

        if(a == end || std::toupper(static_cast<unsigned char>(*a)) != 'X')
        {
            //rem::write() << " base 16 :Rejected @prefix '" << color::yellow << *a << color::reset << "'.";
            return rem::Rejected;
        }
    }
    else
        if(*a !='$') // hard coded
            return rem::Rejected;
    ++a;

    loop16:
    //rem::debug() << "loop16: a on '" << color::yellow << *a << color::reset << '\'';
    while((a != end) && std::isxdigit(static_cast<unsigned char>(*a))) buf << *a++;
    if((a != end) && (*a == '\'')){ ++a; goto loop16; }
    if(a==cursor) return rem::Rejected;
    //rem::debug() << rem::fn::func << "buffer contents '" << color::yellow << buf() << color::reset << '\'';
    segment = {cursor, a};
    //    Rem::Debug() << "[Hex] : Sequence ["
    //    << Color::Yellow << std::string(num_details.seq.begin(), num_details.seq.end())
    //    << Color::Reset << "] Length: "
    //    << Color::LightCoral << num_details.seq.length()
    //    << Color::White <<  " -> Buffer:["
    //    << Color::Yellow << Buf
    //    << Color::Reset << "] ";
    if(buf.empty()) return rem::Rejected;
    std::uint64_t value{};
    const rem::code R = parse_digits(buf, 16, value);
    if (R != rem::Accepted)
        return R;
    num_value = static_cast<double>(value);
    scale_value();
    return rem::Accepted;
}




#pragma endregion numeric_scanners
/////////////------------------------------------ Numeric scanners End-------------------------------------------------

std::pair<rem::code, sl::string::location<std::string_view>> scanner::scan_seq(std::string_view seq)
{
    // log::debug << "scan_seq: '" << color::Yellow << seq << color::Reset << "'" << log::eol << "length :"  << color::Yellow << (int)seq.length() << color::R << log::end;
    auto a = cursor;
    auto b = a + seq.length();
    auto loc = location_data;
    // log::write << "cursor " << color::Yellow << cursor << color::Reset << color::R << log::end;

    if(b > end) return {rem::Rejected, {}};
    if(std::equal(a, b, seq.begin()))
    {
        //cursor = b;
        loc = {
            .line = location_data.line,
            .column = static_cast<u32>(location_data.column),
            .offset = static_cast<u32>(cursor - begin),
            .begin = a,
            .end = b,
            .length = seq.length(),
        };
        loc.offset = loc.offset ? loc.offset : loc.offset-1;
        step(loc.length);
        return {rem::Ready, loc};
    }
    return {rem::Rejected, {}};
}
}
