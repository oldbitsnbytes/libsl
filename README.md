# sl - Standalone C++ Console Text Journal Library and other support class tools. 

A C++ library for managing console-based text journals. It includes logging, object management, and string analysis tools.

## Author
**Serge Lussier (oldbitsnbytes)**

- This project is a personal hobby project and not intended to be standard and conforming, professional.  

## Features
- **Hierarchical Scoped Logging:** Log entries can be  grouped into scopes as indented lines (e.g., functions, loops) to trace execution flow
- To start a new (inner) RAII scope:
```code 
      auto _ = log::enter(); // For now the default "scope title" is the call to std::source_location : current.  
```
- RAII managed. log::scope::~scope() makes current scope global pointer to points back to the parent scope - root scope being the persistant root parent. 
- **Thread-Safe Asynchronous I/O:** Logging operations are handled by a background thread to prevent blocking the main execution.
- ---
- **Tree-Based Object Management:** An `object` system for managing entities in a structured hierarchy.
- **Expression Scanning:** A scanner for parsing numbers (binary, octal, decimal, hex), identifiers, and expressions.
- **Visuals:** Support for colors and glyphs for terminal output.
---
## Technical Specifications
- **Standard:** C++20
- **Database:** SQLite3 integration for the future usage.
- **Key Components:**
    - `sl::log`: Scoped logging system. (In construction)
    - `sl::object`: Tree-based structure management.(In construction)
    - `sl::lang::scanner`: Input analysis and numeric parsing.
    - `sl::string`: String handling with tokenization and formatting. 

## Usage
The library is modular. Use the `playground/` directory as a reference for examples of how to initialize the log thread, manage objects, and perform scans.

## Changelog
- More fizes to log::scope, and some tests in scanner about log::scope (80fbb59)
- docs: add changelog to README.md (8cd553f)
- Resolve merge conflicts using remote version (1d595ff)
- Refactor log system and update scanner (77cc9ed)
- log::scope :  tests d'exploration... (4e0613e)
- Update README with logging scope and threading details (f5b37a8)
- Refine project description for clarity and conciseness (785e119)
- Revise README for clarity and detail (24ffef3)
- Fix some typos in log.h (76557f9)
- Remove useless comments (edited on site) (b455991)


---
*Open source FREE licences also apply to the code from the author (Serge Lussier).*
*Note: Code not authored by Serge Lussier is marked with a notice and a link; Also noted when modified and adapted*
