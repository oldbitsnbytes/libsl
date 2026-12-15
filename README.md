# sl - Standalone C++ Console Text Journal Library and other support class tools. 

A C++ library for managing console-based text journals. It includes logging, object management, and string analysis tools.

## Author
**Serge Lussier (oldbitsnbytes)**

- This project is a personal hobby project and not intended to be standard and conforming, professional.  

## Features
- **Hierarchical Scoped Logging:** Log entries can be  grouped into scopes as indented lines (e.g., functions, loops) to trace execution flow
- To start a new (inner) RAII scope:
```code 
      auto _ = log::enter("[sub-bloc's title]"); // As of  now the default "scope title" is composed by
      //the title text + the call to std::source_location::current().  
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

### 2026-12-14
- 📁 Updated documentation files:
  - `docs/changelog.html`
  - `docs/index.html`
  - `docs/journal.html`
- 🧩 Modified core components:
  - `sl/glyphs.cxx` & `sl/glyphs.h`
  - `sl/log.file.cxx`
  - `sl/rem.cxx`
  - `sl/unicode_glyphs_table.i.h`
- 🔄 Refactored logging system for better thread safety
- 🧹 Cleaned up README.md formatting and structure

### 2026-12-13
- 📝 Added conversation excerpt with qwen3-8b to docs
- 📚 Improved project description clarity

### 2026-12-12
- 🧪 Expanded testing for log::scope functionality
- 🧠 Enhanced scanner capabilities for expression parsing

## Some outputs from the atual status and test playground results 
### 2026-12-15
```
Now testing scanner with 42.042
✓ Ready
log::file::close filesystem : [👍 Ok].
[main thread] log::file::open :[08:48:34.065]
[Info] file: playground.cxx      Line #253  ⨍:playground::start_log_thread()
Started logbook thread.
  [08:48:34.069] File: playground.cxx| Line #293| Function: playground::run()
  Playground is set
  Starting log thread.
  [Info] Create parent-child object:
    [08:48:34.069] File: playground.cxx| Line #270| Function: playground::test_scan_number(std::string_view)
    Test scan numeric expression literal:
      [08:48:34.069] File: scanner.cxx| Line #142| Function: sl::lang::scanner::scan_num_expr()
      testing log::scope:
      scanning numeric expression
      [Debug] state:
      42.042
      
        [08:48:34.069] File: scanner.cxx| Line #603| Function: sl::lang::scanner::numbers::operator()
        Performing scan :
      [Debug] sync'ing
    scanned: [42.042000]:f32 -> <✓ Ready>;
  [Info] Deleting parent object:
    [08:48:34.069] File: object.cxx| Line #10| Function: sl::object::~object()
    Delete 
    [Info] destructor->[anon]
      [08:48:34.069] File: object.cxx| Line #10| Function: sl::object::~object()
      Delete 
      [Info] destructor->[anon]
  [Info] file: playground.cxx      Line #260  ⨍:playground::end_log_thread()
log::file::close filesystem @08:48:34.565 : [🌟 Success ].
➜ ~/Public/code/c++/github/libsl++/build/playground ⚡( main)

```
---
Todo
- Handling system's signals:
- segv
- abort
- interrupted (user)
- hup
- terminate
- quit
- whinch
- Threads: race condition protection
- RAII Rigor
  (Below is in french; I will update translation later. ) :
  ✅ Format à intégrer
- Indentation des listes (  -  pour les sous-éléments)
- Espacement entre les sections (ligne vide après le code bloc)
- Conformité avec le style actuel du fichier (ex. : --- comme séparateur)
---
*Open source FREE licences also apply to the code from the author (Serge Lussier).*
*Note: Code not authored by Serge Lussier is marked with a notice and a link; Also noted when modified and adapted*