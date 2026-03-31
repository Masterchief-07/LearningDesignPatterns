# Template Method

## Overview

**Template Method** defines the skeleton of an algorithm in a base class,
deferring some steps to subclasses. Subclasses can override specific steps of
the algorithm without changing its overall structure.

This is one of the most fundamental patterns for code reuse through
**inheritance**: the invariant parts of an algorithm are written once in the
base class, while the variable parts become overridable *hooks*.

---

## When to Use

- Multiple classes share the **same algorithm structure** but differ in
  specific steps.
- You want to **control** which parts of an algorithm subclasses may override
  (extension points) and which they may not.
- You need to eliminate code duplication by pulling the common algorithm
  skeleton into a single place.

---

## Why

| Benefits | Costs |
|----------|-------|
| Code reuse — invariant parts written once | Tied to inheritance (harder to compose than Strategy) |
| Controlled extension — base class decides which steps are overridable | Subclass explosion if many orthogonal dimensions vary |
| Consistent algorithm structure enforced by the base | Violating LSP is easy if hooks have subtle contracts |

### Difference from Strategy

| Template Method | Strategy |
|-----------------|----------|
| Uses **inheritance** — subclass overrides steps | Uses **composition** — context delegates to a strategy object |
| Algorithm skeleton fixed in base class | Algorithm is entirely encapsulated in the strategy |
| Compile-time binding (static dispatch) | Runtime binding (dynamic dispatch) or compile-time via templates |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|----------------|
| **AbstractClass** | Defines the `templateMethod()` with the algorithm skeleton; calls primitive operations |
| **Primitive operations** | Pure virtual methods that subclasses **must** override |
| **Hook operations** | Virtual methods with a default implementation that subclasses **may** override |
| **ConcreteClass** | Implements the primitive operations for a specific variant |

### Collaboration

1. A client calls `templateMethod()` on an **AbstractClass** reference.
2. `templateMethod()` calls a mix of concrete, primitive, and hook methods
   in a fixed sequence.
3. The **ConcreteClass** supplies the variable behavior through overrides.

### Class Diagram

```mermaid
classDiagram
    class AbstractClass {
        +templateMethod()
        #primitiveOp1()*
        #primitiveOp2()*
        #hook()
    }
    class ConcreteClassA {
        #primitiveOp1()
        #primitiveOp2()
    }
    class ConcreteClassB {
        #primitiveOp1()
        #primitiveOp2()
        #hook()
    }

    AbstractClass <|-- ConcreteClassA
    AbstractClass <|-- ConcreteClassB
```

---

## C++23 Notes

- **Concepts** can constrain template parameters that play the role of the
  abstract class in a CRTP (Curiously Recurring Template Pattern) variant.
- **`std::format`** — Used for clean, type-safe output.
- The pattern is fundamentally about inheritance, so it does not benefit from
  `std::variant` the way State or Visitor can.

---

## Example Index

| File | What it demonstrates |
|------|----------------------|
| `examples/basic.cpp` | Data-mining framework with `CSVMiner` and `JSONMiner` overriding file-handling steps |
