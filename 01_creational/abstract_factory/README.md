# Abstract Factory

## Overview

The **Abstract Factory** pattern provides an interface for creating *families*
of related or dependent objects without specifying their concrete classes.
Where Factory Method creates one product, Abstract Factory creates an entire
set of products that belong together.

## When to Use

- A system must work with multiple families of products (e.g. cross-platform
  UI toolkits, database drivers, themed component sets).
- You want to enforce that products from the same family are used together
  (a Windows button with a Windows checkbox, not mixed with Linux widgets).
- Product families may grow, and you want to add a new family without changing
  existing client code.

## Why

| Benefits | Costs |
|----------|-------|
| Enforces consistency within a product family. | Adding a new *product kind* (e.g. a Slider) forces changes in every factory. |
| Isolates client from concrete product classes. | More interfaces and classes than a simple factory. |
| Swapping an entire family is a single-line change. | Can feel over-engineered if there is only one family. |

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **AbstractFactory** | Declares creation methods for each abstract product. |
| **ConcreteFactory** | Implements creation methods for a specific family. |
| **AbstractProduct** | Interface for a kind of product (e.g. Button). |
| **ConcreteProduct** | Family-specific implementation (e.g. WindowsButton). |
| **Client** | Uses only AbstractFactory and AbstractProduct interfaces. |

### Collaboration

1. Client receives a ConcreteFactory (e.g. via dependency injection or config).
2. Client calls factory methods to obtain products — it never knows the
   concrete types.
3. All products created by one factory are guaranteed to be compatible.

### Class Diagram

```mermaid
classDiagram
    class UIFactory {
        <<interface>>
        +createButton()* Button
        +createCheckbox()* Checkbox
    }
    class WindowsFactory {
        +createButton() Button
        +createCheckbox() Checkbox
    }
    class LinuxFactory {
        +createButton() Button
        +createCheckbox() Checkbox
    }

    class Button {
        <<interface>>
        +render()*
    }
    class WindowsButton {
        +render()
    }
    class LinuxButton {
        +render()
    }

    class Checkbox {
        <<interface>>
        +render()*
    }
    class WindowsCheckbox {
        +render()
    }
    class LinuxCheckbox {
        +render()
    }

    UIFactory <|.. WindowsFactory
    UIFactory <|.. LinuxFactory
    Button <|.. WindowsButton
    Button <|.. LinuxButton
    Checkbox <|.. WindowsCheckbox
    Checkbox <|.. LinuxCheckbox
    UIFactory ..> Button : creates
    UIFactory ..> Checkbox : creates
```

## C++23 Notes

- Factory methods return `std::unique_ptr<Product>` for clear ownership.
- `std::format` replaces verbose `operator<<` chains for display output.
- Concepts could constrain what qualifies as a valid factory at compile time.

## Example Index

| File | What it shows |
|------|---------------|
| `examples/basic.cpp` | Cross-platform UI toolkit with Windows and Linux widget families. |
