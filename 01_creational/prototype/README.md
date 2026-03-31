# Prototype

## Overview

The **Prototype** pattern creates new objects by *cloning* an existing instance
(the prototype) rather than constructing from scratch. You register a set of
prototypical objects and produce new ones by copying them.

## When to Use

- Creating an object from scratch is expensive (heavy initialisation, database
  lookup, file parsing) but copying one is cheap.
- You need many objects that differ only slightly from a base configuration.
- You want to avoid a parallel hierarchy of factories just to create different
  product variants.

## Why

| Benefits | Costs |
|----------|-------|
| Avoids expensive or complex construction — just clone and tweak. | Deep-copy semantics must be implemented correctly for every class. |
| Reduces subclass proliferation for creation. | Cloning objects with circular references can be tricky. |
| New variants can be added at runtime by registering new prototypes. | Extra effort to maintain clone methods when fields change. |

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Prototype** | Declares a `clone()` interface. |
| **ConcretePrototype** | Implements `clone()` by copying itself. |
| **Client / Registry** | Stores prototypes and creates new objects by cloning them. |

### Collaboration

1. Client (or a registry) holds a collection of prototype instances.
2. When a new object is needed, the client calls `clone()` on the
   appropriate prototype.
3. The client may then customise the cloned object before using it.

### Class Diagram

```mermaid
classDiagram
    class Shape {
        <<abstract>>
        +clone()* unique_ptr~Shape~
        +describe()*
    }
    class Circle {
        -radius_ : double
        -x_, y_ : double
        +clone() unique_ptr~Shape~
        +describe()
    }
    class Rectangle {
        -width_, height_ : double
        -x_, y_ : double
        +clone() unique_ptr~Shape~
        +describe()
    }
    class PrototypeRegistry {
        -prototypes_ : map
        +addPrototype(key, Shape)
        +create(key) unique_ptr~Shape~
    }

    Shape <|-- Circle
    Shape <|-- Rectangle
    PrototypeRegistry o-- Shape : stores prototypes
```

## C++23 Notes

- `clone()` returns `std::unique_ptr<Shape>` — ownership is explicit and
  leak-free.
- `std::unordered_map` with `std::string` keys makes a clean prototype
  registry.
- `std::format` provides type-safe, readable output for describing clones.

## Example Index

| File | What it shows |
|------|---------------|
| `examples/basic.cpp` | Shape prototype registry — clone, modify, and print shapes. |
