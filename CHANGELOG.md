# Changelog

## [Unreleased]
### Fixed
- **`sl::log`**: Prevented use-after-free when logging after the `log` instance is destroyed — `log::~log()` now clears `out_file` after deleting it, and `log::entry::operator<<(log::ctrl)` / `log::open/stop/close()` guard against a null `out_file` instead of dereferencing freed memory.
- **`sl::glyphs`**: Corrected `grapheme::open_folder` name mapping from
  `"folder"` to `"open_folder"`.
- **`sl::lang::scanner`**: Replaced `std::stoi` with non-throwing
  `std::from_chars` for base 2, 8 and 16 numeric scanning, preventing
  uncaught `std::invalid_argument`/`std::out_of_range` exceptions on large
  literals or `b`/`B`-prefixed inputs.
### Changed
- Numeric scan errors now propagate as `rem::Invalid` / `rem::Overflow`
  through `scanner::numbers::operator()` and `scanner::scan_num_expr()`.
- Added bounds guards in base 2, 8 and 16 prefix and digit scanning; base 10
  scanning remains unchanged.

## [1.0.15] - 2026-12-08
### Updated
- **Documentation**: Updated `README.md` changelog and `CHANGELOG.md` with recent git history.
- **Logging**: Improved `log::scope` and added scanner tests.
- **Refactoring**: Refactored log system and updated scanner.
- **README**: Revised for clarity, conciseness, and detail.
- **Bug Fixes**: Fixed typos in `log.h`.

## [1.0.14] - 2026-12-02
### Updated
- **`sl::object`**: Made `next()` and `previous()` functions virtual to support polymorphic behavior in object hierarchies.
- **Documentation**: Executed the "Update Docs" protocol and updated relevant documentation.
  
## [1.0.13] - 2026-12-01
### Fixed
- **`sl::object`**: Added safety checks to ensure `next()`, `previous()`, and `detach()` do not proceed if the parent object is null.
### Updated
- **Documentation**: Updated `README.md` with the latest test results and log data.
- **Protocole**: Executed the "Update Docs" protocol as defined in `.update_docs_protocole.md`.
  
## [1.0.12] - 2026-12-01
### Updated
- **Documentation**: Updated `README.md` with the latest console output and `playground_logs.log` content.
  
## [1.0.11] - 2026-12-01
### Updated
- **Documentation**: Updated `README.md` with the latest console output and `playground_logs.log` content.
  
## [1.0.10] - 2026-12-01
### Fixed
- **Playground**: Added missing `end_log_thread()` call in `playground::run()` to ensure proper resource cleanup.
### Updated
- **Documentation**: Updated `README.md` with the latest test results.
  
## [1.0.9] - 2026-12-01
### Added
- **Logging System**: Introduced a thread-safe logging system (`sl::log`) with asynchronous file writing and multi-channel support.
### Updated
- **Documentation**: Updated `README.md` with logging system details and the latest test results.
- **Playground**: Updated playground to integrate with the new logging system.
  
## [1.0.8] - 2026-12-01
### Updated
- **Build System**: Simplified `CMakeLists.txt` to use `BUILD_SHARED_LIBS` for switching between static and shared libraries.
- **Documentation**: Updated `README.md` with the latest `playground` test results.
  
## [1.0.7] - 2026-12-01
### Updated
- **Documentation**: Updated `README.md` with the latest `playground` test results.
  
## [1.0.6] - 2026-12-01
### Added
- **Playground Integration**: Added automated execution of the `playground` test suite to the documentation workflow.
- **Documentation**: Updated `README.md` to include a "Latest Test Results" section and updated "Project Review" summary.
  
## [1.0.5] - 2026-12-01
### Added
- **`playground`**: Added a testing suite for verifying library components, specifically focusing on `sl::lang::scanner` numeric parsing.
- **Documentation**: Updated `README.md` to include the playground component.
  
## [1.0.4] - 2026-12-01
### Updated
- **README.md**: Re-created the README.md with comprehensive class descriptions and notes on the library's role as a base for other projects.
  
## [1.0.3] - 2026-12-01
### Updated
- **README.md**: Re-created the README.md with comprehensive class descriptions and notes on the library's role as a base for other projects.
  
## [1.0.2] - 2026-12-01
### Removed
- **`sl::buffer`**: Removed the memory buffer class and associated files.
### Updated
- **README.md**: Removed `sl::buffer` documentation and updated class descriptions.
  
## [1.0.1] - 2026-12-01
### Updated
- **README.md**: Expanded the documentation to include detailed descriptions of classes (`sl::buffer`, `sl::string`, `sl::color`) and data structures within the `rem` namespace.
  
## [1.0.0] - 2026-12-01
### Added
- Core `sl` library including `buffer`, `string`, `color`, and `rem` modules.
- `playground` application for library testing.
- `README.md` with project description.
- `LICENSE` and `.gitignore` files.
- CMake build system.