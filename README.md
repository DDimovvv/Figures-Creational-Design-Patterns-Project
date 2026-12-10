# Figures
 
A C++ console application for working with 2D figures. Figures can be created
randomly, read from the standard input or loaded from a text file. Once loaded,
they can be listed, deleted, duplicated and stored back into a file.
 
The project is built around several classic design patterns and is covered by
unit tests. Adding a new type of figure does not require changes to the
existing factories.
 
## Table of contents
 
- [Features](#features)
- [Supported figures](#supported-figures)
- [Technologies](#technologies)
- [Building](#building)
- [Running the application](#running-the-application)
- [Running the tests](#running-the-tests)
- [Project structure](#project-structure)
- [Design](#design)
- [Adding a new figure](#adding-a-new-figure)
- [Credits](#credits)
 
## Features
 
- Three input methods: `random`, `stdin` and `file`.
- Operations on the list of figures:
  - list all figures,
  - delete a figure,
  - duplicate a figure (the copy is added to the end of the list),
  - store the list into a file.
- Immutable figures that validate their parameters in the constructor.
- Conversion of a figure to a string and back.
- Graceful handling of invalid input: a bad line is reported and skipped, and
  the program keeps running.
 
## Supported figures
 
| Figure      | Parameters                  | String representation |
|-------------|-----------------------------|-----------------------|
| `Triangle`  | three sides                 | `triangle 10 20 30`   |
| `Circle`    | radius                      | `circle 2.2`          |
| `Rectangle` | two sides                   | `rectangle 3 4`       |
 
Every figure can calculate its perimeter. A figure cannot be created with
invalid parameters (non-positive or non-finite values, sides that do not form a
triangle, a perimeter that overflows `double`). In these cases the constructor
throws an exception.
 
The figure name is case-sensitive when parsing, so `Triangle 10 20 30` and
`triangle 10 20 30` are not equivalent. Figures have to be always written in lowercase.
 
## Technologies
 
- **C++** (C++20 is recommended, e.g. for `<numbers>`)
- **CMake** 3.24 or newer
- **[Catch2](https://github.com/catchorg/Catch2)** (v3) for unit testing,
  fetched automatically by CMake if it is not installed
- **CTest** for running the tests
- **Visual Studio 2022**, used as the development environment
- **Git** and **GitHub** for version control
 
The project structure is based on the
[simple CMake template](https://github.com/semerdzhiev/cmake-templates/tree/main/simple).
 
## Building
 
### Requirements
 
- A C++ compiler with C++20 support (MSVC, GCC or Clang)
- CMake 3.24+
- An internet connection on the first build, so that Catch2 can be downloaded
 
### From the command line
 
```bash
cmake -B .build
cmake --build .build
```
 
When using a multi-configuration generator (such as Visual Studio), select the
configuration while building:
 
```bash
cmake --build .build --config Debug
```
 
When using a single-configuration generator (such as Ninja or Make), use a
separate build directory for each configuration:
 
```bash
cmake -B .build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build .build-debug
```
 
### From Visual Studio
 
1. Open **File → Open → Folder** and select the project directory.
2. Wait for the message `CMake generation finished`.
3. Select `figures.exe` as the startup item and press **F5**.
 
## Running the application
 
Start the executable (named `figures`). The program asks how the figures
should be created:
 
```
Enter desired input method (random, stdin, file): file
Enter file name: figures.txt
Enter how many figures you want to create: 3
```
 
| Method   | Description                                                      |
|----------|------------------------------------------------------------------|
| `random` | Figures with random valid parameters are generated.              |
| `stdin`  | Figures are read from the standard input, one per line.          |
| `file`   | Figures are read from a text file, one per line.                 |
 
After the figures are loaded, a menu is shown:
 
```
1. List all figures to STDOUT.
2. Delete a figure from the list.
3. Duplicate a figure in the list.
4. Store the resulting list back into a file.
5. Exit the program.
```
 
Positions of figures are counted from 1.
 
### Input file format
 
A plain text file with one figure per line, using the string representation
of each figure:
 
```
triangle 10 20 30
circle 2.2
rectangle 3 4
```
 
Lines that cannot be parsed (for example `triangle 10 abc 30`,
`unknown 1 2 3` or `triangle -10 20 30`) are reported and skipped.
 
## Running the tests
 
```bash
ctest --test-dir .build --output-on-failure
```
 
Or run the test executable directly. Catch2 supports filtering by tag:
 
```bash
unit-tests "[triangle]"
```
 
In Visual Studio the tests are available in **Test → Test Explorer**.
 
The tests cover:
 
- perimeter calculation for every figure,
- rejection of invalid parameters and perimeter overflow,
- conversion to string and cloning,
- parsing of valid and invalid string representations,
- reading from streams (including empty and invalid input),
- the range and distribution of randomly generated figures,
- the abstract factory, the list of figures and the figure registry.
 
## Project structure
 
```
.
├── CMakeLists.txt          # Top-level build configuration
├── cmake/                  # Shared settings and dependencies
├── src/
│   ├── figure.h                    # Abstract base class of all figures
│   ├── string_convertible.h        # Interface: conversion to string
│   ├── cloneable.h                 # Interface: polymorphic cloning
│   ├── triangle.h / .cpp
│   ├── circle.h / .cpp
│   ├── rectangle.h / .cpp
│   ├── validation.h / .cpp         # Shared parameter checks
│   ├── figure_registry.h / .cpp    # Registry of figure types
│   ├── string_to_figure.h / .cpp   # String -> figure conversion
│   ├── figure_factory.h            # Common interface of figure factories
│   ├── random_figure_factory.h / .cpp
│   ├── stream_figure_factory.h / .cpp
│   ├── abstract_figure_factory.h / .cpp
│   ├── figure_list.h / .cpp        # The list of figures and its operations
│   └── application.cpp             # Console menu and entry point
└── test/                   # Catch2 unit tests
```
 
## Design
 
| Pattern              | Where it is used                                                                 |
|----------------------|----------------------------------------------------------------------------------|
| **Prototype**        | `clone()` copies a figure without knowing its concrete type.                     |
| **Factory**          | `RandomFigureFactory` and `StreamFigureFactory` create figures.|
| **Abstract Factory** | `AbstractFigureFactory` returns the right figure factory for the chosen input.   |
| **Singleton**        | `FigureRegistry` is the single registry of figure types.                         |
 
Other design decisions:
 
- **Immutability and invariants.** A figure is validated once, in its
  constructor, so an invalid figure can never exist.
- **Streams instead of hard-coded sources.** `StreamFigureFactory` reads from any
  `std::istream` (standard input, a file or a string stream), and
  `FigureList::print` writes to any `std::ostream`. The same code lists the
  figures on the screen and stores them into a file.
- **Self-registering figures.** C++ has no reflection, so every figure registers
  itself (name, number of parameters and a creator function) in
  `FigureRegistry`. `StringToFigure` and `RandomFigureFactory` use only the
  registry and know nothing about concrete figures.
 
## Adding a new figure
 
1. Create the class (for example `Square`) by inheriting `Figure` and
   validating its parameters in the constructor. Implement `perimeter()`,
   `toString()` and `clone()`.
2. Register it at the end of its `.cpp` file:
 
   ```cpp
   namespace {
   [[maybe_unused]] const bool registered = FigureRegistry::instance().add(
       "square", 1,
       [](const std::vector<double>& p) {
           return std::make_unique<Square>(p[0]);
       });
   }
   ```
 
3. Add the new files to `target_sources` in `src/CMakeLists.txt`.
4. Add unit tests.
 
No changes are needed in `StringToFigure` or `RandomFigureFactory`.
 
## Author
 
Daniel Dimov — [@DDimovv](https://github.com/DDimovvv)
 