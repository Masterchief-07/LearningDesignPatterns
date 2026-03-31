# Mediator

## Overview

Mediator defines an object that **encapsulates how a set of objects interact**.
Instead of objects referring to each other directly, they communicate through
the mediator, promoting loose coupling.

## When to use

- A set of objects communicate in complex, hard-to-understand ways.
- Many-to-many relationships between objects make the system difficult
  to maintain.
- You want to customize the interaction logic without subclassing every
  participant.

## Why

| Benefits | Costs |
|---|---|
| Reduces direct coupling — colleagues only know the mediator | The mediator can become a "god object" if overloaded |
| Centralizes interaction logic in one place | Adds an extra layer of indirection |
| Easy to change interaction rules independently | |

## How

### Participants / Roles

| Role | Description |
|---|---|
| **Mediator** | Defines the interface for communication between Colleagues |
| **ConcreteMediator** | Implements cooperation between Colleagues; knows and maintains them |
| **Colleague** | Each colleague communicates with others *only* through the Mediator |

### Collaboration

1. Colleagues send messages to the Mediator instead of directly to each other.
2. The Mediator receives the message and decides which other Colleagues to
   notify and how.

### Class Diagram

```mermaid
classDiagram
    class ChatRoom {
        -users_ : vector~shared_ptr~User~~
        +addUser(user) void
        +sendMessage(message, sender) void
    }
    class User {
        -name_ : string
        -room_ : ChatRoom*
        +send(message) void
        +receive(sender, message) void
    }

    ChatRoom "1" o-- "*" User : manages
    User --> ChatRoom : sends via
```

## C++23 Notes

- `std::format` for clean message formatting.
- `std::shared_ptr` / raw non-owning pointers model the relationship between
  the room and its users without ownership ambiguity.
- `std::ranges::for_each` or range-for can distribute messages cleanly.

## Example Index

| File | Description |
|---|---|
| `examples/basic.cpp` | Chat room mediating messages between users |
