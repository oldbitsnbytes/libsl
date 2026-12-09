#include "playground.h"


rem::code playground::start_log_thread()
{
    m_log.open(std::ios_base::out|std::ios_base::trunc);
    log::info << rem::this_location() << log::eol;
    log::write << "Started logbook thread." << log::eol;
    return rem::Ready;
}

rem::code playground::end_log_thread()
{
    log::info << rem::this_location() << log::eol;
    m_log.stop(); // waits for  the book::file::run to gracefully terminates.
    return rem::Done;
}


rem::code playground::test_scan_number(std::string_view num_text)
{
    sl::lang::scanner scanner;
    scanner = num_text;
    auto result = scanner.scan_num_expr();
    if (!result.first) {
        std::cerr << result.first << std::endl;
        auto id = scanner.scan_identifier();
        std::cerr << id.first << std::endl;
        if (!id.first) {
            std::cerr << id.first << std::endl;
            return id.first;
        }
        std::cout << "scanned '" << id.second << "'" << std::endl;
    }
    // number test is  valid:
    auto n = result.second;
    std::cerr <<  "scanned: [" << n.value<float>() <<"]:" << sl::lang::component::type_name(n.value_type) << " -> "<< result.first  <<  ";" << std::endl;
    return rem::Ready;
}


rem::code playground::run()
{
    playground play;
    play.start_log_thread();
    auto _ = log::enter("Playground is set");
    log::message << "Starting log thread." << log::eol;

    auto* parent = new sl::object();
    auto* child = new sl::object(parent);
    std::cout << " Now testing scanner with 42.042" << std::endl;
    std::cerr << playground::test_scan_number("42.042") << std::endl;
    delete parent;
    play.end_log_thread();
    return rem::Ready;
}


