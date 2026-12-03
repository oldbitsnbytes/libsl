//
// Created by bretzelus on 2026-07-01.
//



#include <sl/log.h>
#include <iostream>


log::wrap::~wrap()
{
    std::cout << "log::wrap::~wrap() -> " << _fnb << std::endl;
    _fnb->detach();
    delete _fnb; ///< if children are still alive, then just too bad now they're deleted.
}

log::file::file(std::string log_filename, std::ios_base::openmode mode_) {
    filename = std::move(log_filename);
    mode = mode_;
    filename += ".log";
}

log::file::~file() {
    //close();
}

rem::code log::file::open() {

    out.open(filename, mode);
    if (out.is_open())
        file_ptr = &out;
    else
        file_ptr = &std::cout;


    //...
    //std::cout << " Starting the file worker thread:" << std::endl;

    is_open = true;
    worker = std::jthread(&log::file::run, this);
    //std::cout << "[main thread] file worker thread started." << std::endl;
    log::info << "[main thread] log::file::open :" <<  log::time << log::eol;
    return rem::Accepted;
}

rem::code log::file::close() {
    //if (!file_ptr)
    //    return rem::Rejected;

    if (file_ptr == &out) {
        std::cout << "log::file::close filesystem : [" << rem::Ok << "]." << std::endl;
        out << "log::file::close filesystem @" << sl::string::HH_MM_SS_mmm() << " : [" << rem::Ok << "]." << std::endl;
        out.close();
    }
    file_ptr = nullptr;
    is_open = false;
    //std::cout << "log::file::close : [" << rem::Accepted << "] - Request worker stop:" << std::endl;

    return rem::Accepted;
}

rem::code log::file::push(std::string str) {
    std::lock_guard<std::recursive_mutex> lock(mtx);
    if (!is_open) {
        //std::cout << "log::file::push : [" << rem::Rejected << "] - !is_open." << std::endl;
        return rem::Rejected;
    }
    // TODO :
    //        Indent using the indentation value held in the current subject instance:
    // if(auto w = log::current_subject().width(); w)
    //     str.insert(0, w, ' ');
    // -----------------------------------------------------------------------------------

    cached_lines.push_back(std::move(str));
    return rem::Accepted;
}

rem::code log::file::flush() {
    std::lock_guard<std::recursive_mutex> lock(mtx);
    if (!is_open) {
        //std::cout << "log::file::flush : [" << rem::Rejected << "] - !is_open." << std::endl;
        return rem::Rejected;
    }
    if (cached_lines.empty()) {
        //std::cout << "log::file::flush : [" << rem::Empty << "]." << std::endl;
        return rem::Empty;
    }
    //std::cout << "log::file::flush : [ flushing " << cached_lines.size() << " lines ]." << std::endl;
    for (const auto& line : cached_lines)
        (*file_ptr) << line << '\n';
 
    cached_lines.clear();
    //std::cout << "log::file::flush : [" << rem::Complete << "]." << std::endl;
    return rem::Complete;
}

void log::file::run(const std::stop_token &stoken) {
    while (!stoken.stop_requested()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // sleep for .5 seconds.
        std::unique_lock<std::recursive_mutex> lock(mtx);
        //std::cout << "log::file::run : [" << rem::Locked << "]." << std::endl;
        if (cached_lines.size() > seuil) {
            flush();
        }
    }
    //std::cout << "log::file::run : [" << rem::Complete << "]. Flushing remaining lines in buffer..." << std::endl;
    flush();
}

void log::file::stop_worker() {
    worker.request_stop();
    stop = true;
}

