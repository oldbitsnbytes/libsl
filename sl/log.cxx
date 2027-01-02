#include "log.h"
//
// Created by bretzelus on 2026-07-01.
//  #include <sl/log.h>  #include <filesystem> #include <iostream>:
 namespace fs = std::filesystem;
 log::file*  log::out_file{nullptr};
 log* log::book{nullptr};

 log::log(std::string log_filename) {
     if (!log::book) {
         log::book = this;
         log::out_file = new log::file(std::move(log_filename));
     }
 }

 log::~log() {
     if (log::book == this) {
         log::book = nullptr;
         delete log::out_file;
         log::out_file = nullptr;
     }
 }


 log::scope log::_root_scope(nullptr, "root-bloc");
 log::scope* log::_current_scope{&log::_root_scope};
 log::scope* log::current_scope() {return  log::_current_scope;}


 log::scope log::enter(std::string const& title_,std::source_location&& loc)
 {
     auto _ = log::scope(log::_current_scope, title_, std::move(loc));
     sl::string text;
     sl::string top;
     text << '[' << sl::string::HH_MM_SS_mmm() << ']';
     text << " File: " << rem::strip_filename(_._location.file_name());
     text << ", Line #" << _._location.line();
     text << ", Function: " << rem::clean_pretty_function(_._location.function_name());
     //auto wd = text.length();
     //for (auto x=0; x<text.length(); x++) { top << sl::border_glyphes_set::Horizontal; }
     //log::write << top << log::eol;
     log::write << text << log::eol;
     log::write << color::Violet << _._title << color::R << log::endl;
     //return std::move(log::scope(log::_current_scope, title_, std::move(loc)));
     return std::move(_);
 }

 std::mutex log::entry::ent_mtx{};

 /**
  * Stops the worker associated with the log instance and closes the associated output file.
  *
  * This method ensures that if the output file is open, the worker is stopped, joined, and the
  * file is properly closed. If the output file is not open, the method returns a Rejected code
  * without performing any operations.
  *
  * @note Never-ever call this method within the own log::file::run thread! duh!!
  * @return rem::code - Returns rem::Accepted if the worker was stopped and the output file was
  *                     successfully closed. Returns rem::Rejected if the output file was not open.
  */
 rem::code log::stop() {
     if (!log::out_file || !log::out_file->is_open)
         return rem::Rejected;
     //std::cout << "log::stop : [" << rem::Accepted << "]." << std::endl;
     log::out_file->stop_worker();
     log::out_file->worker.join();
     close();
     return rem::Accepted;
 }

 rem::code log::open(std::ios_base::openmode a_mode) {

     std::lock_guard<std::mutex> lock(log::entry::ent_mtx);
     if (!log::out_file || log::out_file->is_open)
         return rem::Rejected;
     log::out_file->mode = a_mode;
     if (!log::out_file->open())
         return rem::Failed;


     // tux::string ouverture = tux::string::now("%A le %d %B %Y, %H:%M:%S");
     // log::info <<  ouverture <<  " : [" <<  rem::Accepted <<  "]." << log::push;
     return rem::Accepted;
 }

 rem::code log::close() {
     if (!log::out_file || !log::out_file->is_open) {
         //std::cout << "log::close : [" << rem::Rejected << "]." << std::endl;
         return rem::Rejected;
     }
     log::out_file->close();
     //std::cout << "log::close : [" << rem::Accepted << "]." << std::endl;

     return rem::Accepted;
 }



const char * log::exception::what() const noexcept {
     if(!_log_.text.empty()) _msg_ = *_log_.text;
     else _msg_ = "Exception message is empty";
     return _msg_.c_str();
 }

 log::exception log::exception::operator[](const log::entry &el) {
     _log_ = el;
     return *this;
 }




 // --------------------------------------------------