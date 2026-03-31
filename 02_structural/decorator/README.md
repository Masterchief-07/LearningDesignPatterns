# Decorator

## Overview

The **Decorator** pattern attaches additional responsibilities to an object
dynamically. Decorators provide a flexible alternative to subclassing for
extending functionality — you can stack multiple decorators at runtime to
compose behavior.

Also known as **Wrapper** (same nickname as Adapter, but the intent differs:
Decorator keeps the *same* interface, Adapter *changes* it).

---

## When to use

- You need to add behavior to individual objects without affecting other objects
  of the same class.
- Extension by subclassing is impractical because it would lead to a
  combinatorial explosion of subclasses (e.g., every combination of toppings on
  a beverage).
- You want to be able to withdraw or reorder responsibilities at runtime.

---

## Why

| Benefits | Costs |
|----------|-------|
| More flexible than static inheritance | Many small objects that look alike — harder to debug |
| Avoids feature-laden classes high up in the hierarchy | Decorator and component are not identical (`dynamic_cast` may fail) |
| Follows the Open/Closed Principle — add behavior without modifying existing classes | Order of wrapping matters and can be a source of subtle bugs |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Component** | Declares the interface for objects that can have responsibilities added |
| **ConcreteComponent** | The base object to which additional behavior is attached |
| **Decorator** | Maintains a reference to a Component and conforms to the Component interface |
| **ConcreteDecorator** | Adds specific responsibility (e.g., Milk, Sugar, Whip) |

### Collaboration

The Decorator forwards requests to its wrapped Component. Before or after
forwarding, it may add its own behavior. Because every decorator *is-a*
Component, decorators can be stacked arbitrarily.

### Class Diagram

```mermaid
classDiagram
    class Beverage {
        <<interface>>
        +cost() double
        +description() string
    }

    class Espresso {
        +cost() double
        +description() string
    }

    class BeverageDecorator {
        #wrapped_: unique_ptr~Beverage~
        +cost() double
        +description() string
    }

    class MilkDecorator {
        +cost() double
        +description() string
    }

    class SugarDecorator {
        +cost() double
        +description() string
    }

    class WhipDecorator {
        +cost() double
        +description() string
    }

    Beverage <|.. Espresso
    Beverage <|.. BeverageDecorator
    BeverageDecorator <|-- MilkDecorator
    BeverageDecorator <|-- SugarDecorator
    BeverageDecorator <|-- WhipDecorator
    BeverageDecorator o-- Beverage : wraps
```

### Adapter vs Decorator

| | Adapter | Decorator |
|-|---------|-----------|
| **Interface** | Changes the interface | Keeps the same interface |
| **Intent** | Make incompatible classes work together | Add responsibilities dynamically |

---

## C++23 notes

- `std::unique_ptr<Beverage>` for wrapping — clear ownership chain.
- `std::format` for readable output.
- Move semantics to thread decorators through factory-style helpers.

---

## Example index

| File | What it demonstrates |
|------|---------------------|
| `examples/basic.cpp` | Coffee shop — stacking Milk, Sugar, Whip decorators |
