# Pattern Classification

The Gang of Four organised their 23 design patterns into three categories based
on what the pattern *does*. Understanding the categories helps you narrow down
which pattern to reach for when you hit a design problem.

---

## Creational Patterns

> Deal with **object creation** — how, when, and by whom objects are
> instantiated.

| Pattern            | One-liner |
|--------------------|-----------|
| Factory Method     | Let subclasses decide which class to instantiate. |
| Abstract Factory   | Create families of related objects without specifying concrete classes. |
| Builder            | Construct complex objects step by step. |
| Prototype          | Clone existing objects instead of creating from scratch. |
| Singleton          | Ensure a class has exactly one instance, globally accessible. |

---

## Structural Patterns

> Deal with **composing classes and objects** into larger structures while
> keeping those structures flexible and efficient.

| Pattern   | One-liner |
|-----------|-----------|
| Adapter   | Make incompatible interfaces work together. |
| Bridge    | Separate an abstraction from its implementation so both can vary. |
| Composite | Treat individual objects and compositions uniformly (tree structures). |
| Decorator | Attach new responsibilities to an object dynamically. |
| Facade    | Provide a simplified interface to a complex subsystem. |
| Flyweight | Share common state among many objects to save memory. |
| Proxy     | Control access to an object through a surrogate. |

---

## Behavioral Patterns

> Deal with **algorithms and communication** between objects — how
> responsibilities are distributed and how objects interact.

| Pattern                  | One-liner |
|--------------------------|-----------|
| Chain of Responsibility  | Pass a request along a chain of handlers until one handles it. |
| Command                  | Encapsulate a request as an object (undo, queue, log). |
| Iterator                 | Access elements of a collection sequentially without exposing internals. |
| Mediator                 | Reduce chaotic dependencies by centralising communication. |
| Memento                  | Capture and restore an object's state without breaking encapsulation. |
| Observer                 | Notify dependents automatically when state changes. |
| State                    | Alter behaviour when internal state changes (object appears to change class). |
| Strategy                 | Define a family of algorithms, encapsulate each, make them interchangeable. |
| Template Method          | Define a skeleton algorithm; let subclasses fill in specific steps. |
| Visitor                  | Add operations to a class hierarchy without modifying the classes. |

---

## Quick Reference

```
Creational (5)     Structural (7)     Behavioral (10)
─────────────      ──────────────     ───────────────
Factory Method     Adapter            Chain of Responsibility
Abstract Factory   Bridge             Command
Builder            Composite          Iterator
Prototype          Decorator          Mediator
Singleton          Facade             Memento
                   Flyweight          Observer
                   Proxy              State
                                      Strategy
                                      Template Method
                                      Visitor
```

Each pattern will be covered in its own folder with a dedicated README and
compilable C++23 examples.
