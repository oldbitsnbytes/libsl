# Technical Description of libsl++

## Project Overview

libsl++ is a C++ library designed for managing console-based text journals with advanced logging, object management, and string analysis capabilities. It provides tools for hierarchical scoped logging, thread-safe asynchronous I/O, and a tree-based object system for structured entity management.

## Key Features

- **Hierarchical Scoped Logging:** Log entries can be grouped into scopes with indentation to trace execution flow. RAII-managed scopes automatically track parent-child relationships.
- **Thread-Safe Asynchronous I/O:** Logging operations run in background threads to prevent blocking the main execution.
- **Tree-Based Object Management:** A system for managing entities in a structured hierarchy.
- **Expression Scanning:** Parses numbers (binary, octal, decimal, hex) and identifiers from input streams.
- **Terminal Visuals:** Supports colors and glyphs for enhanced output.

## Technical Specifications

- **Standard:** C++20
- **Database Integration:** SQLite3 (planned for future use)
- **Core Components:**
  - `sl::log`: Scoped logging system
  - `sl::object`: Tree-based structure management
  - `sl::lang::scanner`: Input analysis and numeric parsing
  - `sl::string`: String handling with tokenization and formatting

## Directory Structure

- `sl/`: Core library implementation
- `playground/`: Example code and test cases
  - `CMakeLists.txt`: Build configuration for examples
  - `main.cxx`: Entry point for demonstration
  - `playground.cxx`: Main test harness
  - `playground.h`: Header for test utilities

## Usage Examples

See the `playground/` directory for practical examples of:
- Initializing the logging thread
- Managing objects in a hierarchy
- Performing numeric expression scans

## Changelog

See [CHANGELOG.md](CHANGELOG.md) for recent updates and version history.

## License

This project uses open-source licenses. See [LICENSE](LICENSE) for details.