# Factory Method

## Overview

The **Factory Method** pattern defines an interface for creating an object but
lets subclasses decide *which* class to instantiate. Instead of calling a
constructor directly, a "creator" class delegates instantiation to a method that
concrete subclasses override.

The result: the client code works with the creator's interface and never needs
to know the exact product type it receives.

## When to Use

- Creation logic varies by context (e.g. different document types, different
  connection drivers).
- You want to add new product types without modifying existing client code.
- A class cannot anticipate which objects it will need to create.

## Why

| Benefits | Costs |
|----------|-------|
| Decouples client from concrete product classes. | Adds an extra level of indirection (more classes). |
| Follows the Open/Closed Principle — new products don't touch existing code. | Each new product requires a matching creator subclass. |
| Centralises creation logic for easier maintenance. | Can be overkill for simple creation scenarios. |

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Product** | Interface for the objects the factory method creates. |
| **ConcreteProduct** | Implements the Product interface. |
| **Creator** | Declares the factory method (may provide a default). |
| **ConcreteCreator** | Overrides the factory method to return a ConcreteProduct. |

### Collaboration

1. Client calls a method on the Creator that internally uses the factory method.
2. The factory method instantiates and returns a ConcreteProduct.
3. The client works with the returned Product through its abstract interface.

### Class Diagram

```mermaid
classDiagram
    class Product {
        <<interface>>
        +open()*
    }
    class ConcreteProductA {
        +open()
    }
    class ConcreteProductB {
        +open()
    }
    class Creator {
        <<abstract>>
        +createProduct()* Product
        +someOperation()
    }
    class ConcreteCreatorA {
        +createProduct() Product
    }
    class ConcreteCreatorB {
        +createProduct() Product
    }

    Product <|.. ConcreteProductA
    Product <|.. ConcreteProductB
    Creator <|-- ConcreteCreatorA
    Creator <|-- ConcreteCreatorB
    Creator ..> Product : creates
    ConcreteCreatorA ..> ConcreteProductA : creates
    ConcreteCreatorB ..> ConcreteProductB : creates
```

## C++23 Notes

- The factory method can return `std::unique_ptr<Product>` to express ownership
  transfer clearly.
- For *fallible* creation (e.g. unknown product type), return
  `std::expected<std::unique_ptr<Product>, std::string>` instead of throwing.
- Use `std::format` for clean, type-safe output.

## Example Index

| File | What it shows |
|------|---------------|
| `examples/basic.cpp` | Classic Document / Application hierarchy with virtual factory method. |
| `examples/expected_factory.cpp` | A Shape factory returning `std::expected` for error handling without exceptions. |
