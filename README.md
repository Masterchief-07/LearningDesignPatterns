# Design Patterns — A Beginner's Course (C++23)

A hands-on, folder-per-pattern course covering every Gang of Four design pattern
with modern, idiomatic **C++23** examples.

## Prerequisites

- Comfortable with C++ basics: classes, inheritance, pointers/references, and
  a rough idea of what templates do.
- A compiler that supports C++23 (GCC 13+, Clang 17+, or MSVC 17.7+).

## How to compile the examples

Each `.cpp` file is self-contained (single-file program with its own `main`).

**GCC / Clang (Linux, macOS, WSL)**

```bash
g++ -std=c++23 -Wall -Wextra -o example example.cpp
./example
```

**MSVC (Windows — Developer Command Prompt)**

```bat
cl /std:c++latest /EHsc /W4 example.cpp
example.exe
```

**CMake (cross-platform)**

```bash
cmake -B build -DCMAKE_CXX_STANDARD=23
cmake --build build
```

## Course map

| #  | Chapter              | What you will learn                                           |
|----|----------------------|---------------------------------------------------------------|
| 00 | **Introduction**     | What patterns are, SOLID principles, pattern classification   |
| 01 | **Creational**       | Factory Method, Abstract Factory, Builder, Prototype, Singleton |
| 02 | **Structural**       | Adapter, Bridge, Composite, Decorator, Facade, Flyweight, Proxy |
| 03 | **Behavioral**       | Chain of Responsibility, Command, Iterator, Mediator, Memento, Observer, State, Strategy, Template Method, Visitor |
| 04 | **C++ Idioms**       | Pimpl, Type Erasure, Policy-Based Design                      |

## Folder structure convention

Every pattern lives in its own folder and follows this layout:

```
pattern_name/
  README.md       — When / Why / How + diagrams
  examples/
    basic.cpp     — minimal, textbook illustration
    *.cpp         — additional real-world or C++23-specific variants
```

## C++23 features used across examples

| Feature            | Where it appears                                    |
|--------------------|-----------------------------------------------------|
| `std::expected`    | Factories, Builders (error handling without throws)  |
| `std::format`      | Observer, Command (clean logging)                    |
| `std::variant`     | State, Visitor (closed type sets)                    |
| `std::optional`    | Builder (optional parts), Prototype                  |
| Concepts           | Strategy, Template Method (constraining interfaces)  |
| `std::ranges`      | Iterator, Composite (range-based traversals)         |
