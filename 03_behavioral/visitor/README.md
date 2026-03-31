# Visitor

## Overview

**Visitor** lets you define a new operation on elements of an object structure
without changing the classes of those elements. You place the new behavior in a
separate *visitor* object and have each element "accept" the visitor, which then
dispatches to the correct overload — a technique known as **double dispatch**.

---

## When to Use

- You need to add **many unrelated operations** to a stable class hierarchy
  without polluting those classes.
- The element hierarchy is **stable** (new shapes are rare), but new operations
  are added frequently.
- You want to gather related operations (e.g., all rendering logic, all
  serialization logic) into a single class instead of scattering them.

---

## Why

| Benefits | Costs |
|----------|-------|
| Gathers related operations in one place | Hard to add new element types (every visitor must be updated) |
| Separates algorithm from object structure (SRP) | Breaks encapsulation — visitors may need access to element internals |
| Adding a new visitor is easy (OCP for operations) | Double-dispatch boilerplate (`accept` in every element) |
| Can accumulate state while traversing | |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|----------------|
| **Element** | Declares `accept(Visitor&)` |
| **ConcreteElement** | Implements `accept` by calling the visitor's matching `visit` overload |
| **Visitor** | Declares a `visit` overload for each ConcreteElement type |
| **ConcreteVisitor** | Implements each `visit` overload with the desired operation |

### Collaboration

1. A client traverses the element structure.
2. For each element, the client calls `element->accept(visitor)`.
3. Inside `accept`, the element calls `visitor.visit(*this)`, dispatching to
   the correct overload (double dispatch).
4. The visitor performs the operation, possibly accumulating results.

### Class Diagram

```mermaid
classDiagram
    class Element {
        <<interface>>
        +accept(Visitor&)*
    }
    class Circle {
        +radius : double
        +accept(Visitor&)
    }
    class Rectangle {
        +width : double
        +height : double
        +accept(Visitor&)
    }
    class Visitor {
        <<interface>>
        +visit(Circle&)*
        +visit(Rectangle&)*
    }
    class AreaVisitor {
        +visit(Circle&)
        +visit(Rectangle&)
    }
    class PerimeterVisitor {
        +visit(Circle&)
        +visit(Rectangle&)
    }

    Element <|-- Circle
    Element <|-- Rectangle
    Visitor <|-- AreaVisitor
    Visitor <|-- PerimeterVisitor
    Element ..> Visitor : accept calls visit
```

---

## C++23 Notes

- **`std::variant` + `std::visit`** — For a *closed* set of element types,
  model elements as `std::variant` and use `std::visit` with overloaded
  lambdas (via an `Overloaded` helper with deduction guides). This eliminates
  the `accept` boilerplate and gives compile-time exhaustiveness checks.
- **`std::numbers::pi`** — Available from `<numbers>` for circle calculations.
- **`std::format`** — Clean, type-safe output.

---

## Example Index

| File | What it demonstrates |
|------|----------------------|
| `examples/basic.cpp` | Classic double-dispatch Visitor — `AreaVisitor` and `PerimeterVisitor` on `Circle`/`Rectangle` |
| `examples/variant_visitor.cpp` | `std::variant` + `std::visit` approach — overloaded lambdas compute area for `Circle`/`Rectangle`/`Triangle` |
