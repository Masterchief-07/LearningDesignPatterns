# Strategy

## Overview

**Strategy** defines a family of algorithms, encapsulates each one, and makes
them interchangeable. The algorithm can vary independently from the clients
that use it. This replaces hard-coded algorithm selection (`if`/`switch`) with
polymorphic dispatch or compile-time selection.

---

## When to Use

- You need **different variants** of an algorithm and want to switch between
  them at runtime (or select at compile time).
- A class has many related conditional branches that each execute a different
  variation of the same behavior.
- You want to isolate algorithm-specific data structures from client code.

---

## Why

| Benefits | Costs |
|----------|-------|
| Eliminates conditional statements for algorithm selection | Clients must be aware of different strategies |
| Easy to add new strategies without modifying existing code (OCP) | Slight overhead from indirection (virtual dispatch or templates) |
| Strategies can be reused across contexts | May be overkill when only two simple variants exist |
| Algorithms can be tested in isolation | |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|----------------|
| **Context** | Maintains a reference to a Strategy and delegates the algorithm call |
| **Strategy** (interface) | Declares the interface common to all supported algorithms |
| **ConcreteStrategy** | Implements the algorithm using the Strategy interface |

### Collaboration

1. The **Context** receives or is configured with a **ConcreteStrategy**.
2. When the algorithm is needed, the **Context** delegates to its **Strategy**.
3. Clients create a **ConcreteStrategy** and pass it to the **Context**.

### Class Diagram

```mermaid
classDiagram
    class Context {
        -strategy : unique_ptr~Strategy~
        +setStrategy(unique_ptr~Strategy~)
        +executeStrategy()
    }
    class Strategy {
        <<interface>>
        +execute()*
    }
    class ConcreteStrategyA {
        +execute()
    }
    class ConcreteStrategyB {
        +execute()
    }

    Context o--> Strategy
    Strategy <|-- ConcreteStrategyA
    Strategy <|-- ConcreteStrategyB
```

---

## C++23 Notes

- **Concepts** can constrain strategy types at compile time, replacing the
  virtual interface with zero-cost abstraction. Define a concept like
  `Sortable` and template the context on any type satisfying it.
- **`std::format`** — Used for clean output in demonstrations.
- **`std::unique_ptr`** — Natural ownership for the runtime polymorphism
  variant.

---

## Example Index

| File | What it demonstrates |
|------|----------------------|
| `examples/basic.cpp` | Classic OOP Strategy — runtime polymorphic sort strategies via `unique_ptr` |
| `examples/concept_strategy.cpp` | Compile-time Strategy using C++20/23 concepts — zero-overhead dispatch |
