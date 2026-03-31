# Builder

## Overview

The **Builder** pattern separates the construction of a complex object from its
representation so that the same construction process can create different
representations. Instead of a constructor with a dozen parameters, you build
the object step by step.

## When to Use

- An object has many optional parts or configuration options (avoiding
  "telescoping constructors").
- Construction is a multi-step process that must follow a certain order.
- The same construction procedure should be able to produce different
  representations of the product.

## Why

| Benefits | Costs |
|----------|-------|
| Eliminates telescoping constructors — each step is named and clear. | More classes/code than a simple constructor. |
| Construction steps can be reused (Director orchestrates). | Product must often be mutable during building. |
| Produces different representations with the same build process. | Overkill for objects with few, required fields. |

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Builder** | Abstract interface declaring build steps. |
| **ConcreteBuilder** | Implements the steps, holds the product being assembled. |
| **Director** | Defines the *order* in which build steps are called. |
| **Product** | The complex object under construction. |

### Collaboration

1. Client creates a ConcreteBuilder and optionally a Director.
2. Director calls build steps on the Builder in a fixed sequence.
3. Client retrieves the finished Product from the Builder.

### Class Diagram

```mermaid
classDiagram
    class Builder {
        <<interface>>
        +addHeading(text)*
        +addParagraph(text)*
        +addImage(url)*
    }
    class HtmlBuilder {
        -html_ : string
        +addHeading(text)
        +addParagraph(text)
        +addImage(url)
        +result() string
    }
    class Director {
        +buildReport(Builder&)
    }
    class Product["HTML string"]

    Builder <|.. HtmlBuilder
    Director ..> Builder : uses
    HtmlBuilder ..> Product : produces
```

## C++23 Notes

- Builder methods can return `*this` for fluent (method-chaining) APIs.
- `std::optional` is ideal for optional product fields (e.g. special
  instructions on a pizza).
- A builder's final `build()` method can return `std::expected` when
  validation might fail.
- `std::format` keeps string assembly clean inside builders.

## Example Index

| File | What it shows |
|------|---------------|
| `examples/basic.cpp` | HTML document builder with a Director that assembles a report page. |
| `examples/fluent_builder.cpp` | Pizza builder using a fluent API and `std::optional` for optional fields. |
