# Iterator

## Overview

Iterator provides a way to access the elements of an aggregate object
sequentially **without exposing its underlying representation**. The client
gets a uniform traversal interface regardless of the container's internals.

## When to use

- You need to traverse a collection without exposing its internal structure.
- You want a uniform traversal interface across different collection types.
- You need multiple simultaneous traversals of the same collection.

## Why

| Benefits | Costs |
|---|---|
| Separates traversal logic from the container | Writing a custom iterator from scratch is verbose |
| Supports multiple independent traversals | Extra classes / boilerplate (mitigated in C++ by ranges) |
| Easy to swap container without changing client code | |

> **Note:** The C++ STL *already* embodies this pattern. Every standard
> container exposes `begin()` / `end()` iterators. C++23's `std::ranges`
> and views make custom iterators even more composable.

## How

### Participants / Roles

| Role | Description |
|---|---|
| **Iterator** | Defines the traversal interface (`operator*`, `operator++`, `operator!=`) |
| **ConcreteIterator** | Implements traversal over a specific aggregate |
| **Aggregate** | Defines the interface for creating an iterator (`begin()`, `end()`) |
| **ConcreteAggregate** | Implements begin/end, returning its concrete iterator |

### Collaboration

1. Client asks the Aggregate for an iterator (or uses range-for, which calls
   `begin()`/`end()` implicitly).
2. The iterator advances through the elements; the client never touches the
   aggregate's storage directly.

### Class Diagram

```mermaid
classDiagram
    class Aggregate {
        <<interface>>
        +begin() Iterator
        +end() Iterator
    }
    class NumberRange {
        -start_ : int
        -end_ : int
        +begin() Iterator
        +end() Iterator
    }
    class Iterator {
        -current_ : int
        +operator*() int
        +operator++() Iterator&
        +operator!=(Iterator) bool
    }

    Aggregate <|.. NumberRange
    NumberRange --> Iterator : creates
```

## C++23 Notes

- `std::ranges::views::filter`, `transform`, etc., compose with any type that
  satisfies the *range* concept (i.e., provides `begin()` / `end()`).
- Writing a minimal iterator that works with range-for requires very little
  boilerplate — see the example.
- `std::ranges::to<>` (C++23) can materialize a lazy view into a container.

## Example Index

| File | Description |
|---|---|
| `examples/basic.cpp` | Custom `NumberRange` with range-for and `std::ranges` composition |
