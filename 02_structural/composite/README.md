# Composite

## Overview

The **Composite** pattern composes objects into tree structures to represent
part-whole hierarchies. It lets clients treat individual objects (*leaves*) and
compositions of objects (*composites*) uniformly through a common interface.

---

## When to use

- You want to represent part-whole hierarchies of objects (file systems, UI
  widget trees, organization charts).
- Clients should be able to ignore the difference between individual objects
  and compositions — the same operations apply to both.

---

## Why

| Benefits | Costs |
|----------|-------|
| Simplifies client code — no type-checking for leaves vs composites | Makes the design overly general; harder to restrict what children a composite can contain |
| Easy to add new component types without changing existing code | Leaf operations that don't make sense on composites (or vice-versa) need careful handling |
| Natural recursive structure maps cleanly to recursive algorithms | |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Component** | Declares the interface shared by leaves and composites |
| **Leaf** | Represents end objects with no children |
| **Composite** | Stores children and implements child-related operations; delegates work to children |

### Collaboration

A client sends a request to the Component interface. If the receiver is a Leaf,
it handles the request directly. If it's a Composite, it typically forwards the
request to its children (and may add its own logic before/after).

```
Component
   ├── Leaf
   └── Composite
         ├── Leaf
         ├── Leaf
         └── Composite
               └── Leaf
```

### Class Diagram

```mermaid
classDiagram
    class FileSystemEntry {
        <<interface>>
        +name() string
        +size() size_t
        +print(indent: int) void
    }

    class File {
        -name_: string
        -size_: size_t
        +name() string
        +size() size_t
    }

    class Directory {
        -name_: string
        -children_: vector~unique_ptr~FileSystemEntry~~
        +name() string
        +size() size_t
        +add(entry: unique_ptr~FileSystemEntry~) void
    }

    FileSystemEntry <|.. File
    FileSystemEntry <|.. Directory
    Directory o-- FileSystemEntry : children
```

---

## C++23 notes

- `std::unique_ptr` for parent-owns-children semantics.
- `std::ranges` / `std::views` for elegant traversal of the tree (see
  `ranges_traversal.cpp`).
- `std::format` for clean indented printing.
- `std::accumulate` or fold expressions for summing sizes.

---

## Example index

| File | What it demonstrates |
|------|---------------------|
| `examples/basic.cpp` | File system tree — build, compute total size |
| `examples/ranges_traversal.cpp` | Recursive flatten + indented tree printing |
