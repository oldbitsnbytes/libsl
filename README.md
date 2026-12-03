# libsl
 
A library of base tools and common components designed to serve as a foundation for other projects.
 
## Disclaimer
This project and subsequent projects that depend on it are personal hobbies and for self-learning purposes. They do not reflect any professional experience, either of the author (Serge Lussier (oldbitsnbytes)) or of others. The set of projects are for personal experimentation.
 
## Overview
`libsl` provides a set of utilities for string manipulation, color management, hierarchical data structures, and lexical analysis. It is intended to be used as a dependency to provide a consistent set of core features across related projects.
 
## Features
- **String Handling**: A `string` class that supports ANSI and CSS color injection, glyph embedding, and tokenization.
- **Color Management**: Support for a wide range of ANSI color codes and CSS-style color names.
- **Object Hierarchy**: A tree-based `object` system for managing parent-child relationships and object serialization.
- **Language Components**: A system for defining types, mnemonics, and operator precedence for parser/compiler construction.
- **Logging System**: A thread-safe logging system with multi-channel support, asynchronous file writing, and custom exceptions.
- **Playground**: A testing suite for verifying library components, including scanner functionality and object hierarchy logic.
- **Glyphs**: A repository of character constants and glyph metadata for UI elements and status indicators.
- **Status Codes**: A standardized set of return codes (`rem::code`), channels, and actions for consistent error and status reporting.
 
## Classes and Components
- **`sl::string`**: A wrapper around `std::string` providing formatting, coloring, and tokenization.
- **`sl::color`**: Manages color palettes, ANSI escape sequences, and CSS-compatible values.
- **`sl::object`**: A base class for hierarchical data structures, facilitating navigation and serialization.
- **`sl::lang::component`**: A system for defining language types, mnemonics, and operator precedence.
- **`sl::lang::scanner`**: A utility for scanning string input, supporting numeric parsing in various bases.
- **`sl::log`**: A logging system providing a thread-safe `entry` structure, asynchronous file writing via a worker thread, and a custom `exception` class.
- **`sl::grapheme`**: A repository of character constants (glyphs) used for UI elements and status icons.
- **`sl::glyph`**: A data structure for representing individual glyphs and their properties.
- **`sl::border_glyphes_set`**: Manages the composition of visual frames and border weights.
- **`playground`**: A test environment for validating core library functionality, such as scanner results.
- **`rem` (namespace)**: Provides identifiers for return codes, message channels, and workflow actions.
 
## Building
The project is built using CMake.
```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
```
 
## License
See the [LICENSE](LICENSE) file for details.
## Author
- **`@2023; 2026, Serge Lussier (oldbitsnbytes)`**
- Contains some external adapted open source code from other author's name, mentionned where it is used.  
