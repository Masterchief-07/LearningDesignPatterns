# Chain of Responsibility

## Overview

Chain of Responsibility passes a request along a chain of handlers.
Each handler decides either to **process** the request or to **forward** it
to the next handler in the chain. The sender never knows which handler will
ultimately service the request.

## When to use

- More than one object may handle a request, and the handler is not known
  a priori.
- You want to issue a request to one of several objects without specifying the
  receiver explicitly.
- The set of handlers or their order should be configurable at runtime.

## Why

| Benefits | Costs |
|---|---|
| Decouples the sender from the receiver | No guarantee the request will be handled |
| Flexible handler ordering at runtime | Debugging can be harder — you need to trace the chain |
| Single Responsibility — each handler does one thing | Slight runtime overhead from traversal |

## How

### Participants / Roles

| Role | Description |
|---|---|
| **Handler** | Declares the interface for handling requests and an optional link to the next handler |
| **ConcreteHandler** | Handles requests it is responsible for; forwards others to the next handler |
| **Client** | Initiates the request to the first handler in the chain |

### Collaboration

1. Client sends a request to the first handler.
2. Each handler inspects the request:
   - If it can handle it → processes it.
   - Otherwise → forwards to the next handler.
3. If no handler processes the request, it falls off the end of the chain
   (optionally handled by a default/catch-all).

### Class Diagram

```mermaid
classDiagram
    class Handler {
        <<abstract>>
        +setNext(Handler*) Handler*
        +handle(Request) void
    }
    class ConcreteHandlerA {
        +handle(Request) void
    }
    class ConcreteHandlerB {
        +handle(Request) void
    }
    class Client

    Handler <|-- ConcreteHandlerA
    Handler <|-- ConcreteHandlerB
    Handler o-- Handler : next
    Client --> Handler : sends request
```

## C++23 Notes

- `std::format` replaces `printf`/`iostream` chains for cleaner output.
- `std::unique_ptr` can own handlers when the chain owns their lifetime;
  raw pointers work fine when ownership lives elsewhere.
- Concepts could constrain what constitutes a valid handler, but in the
  classic OOP form inheritance is the natural fit.

## Example Index

| File | Description |
|---|---|
| `examples/basic.cpp` | Support-ticket system routed through a handler chain |
