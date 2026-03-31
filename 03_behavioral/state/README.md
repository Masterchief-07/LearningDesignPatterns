# State

## Overview

**State** lets an object alter its behavior when its internal state changes —
the object appears to change its class. Instead of scattering `if`/`switch`
checks throughout the code, each state is encapsulated in its own class, and
the context delegates behavior to the current state object.

---

## When to Use

- An object's behavior depends on its state and must change **at runtime**.
- Operations contain large conditional statements that depend on the object's
  state (often represented by an enum or set of booleans).
- You want state transitions to be **explicit** and auditable.

---

## Why

| Benefits | Costs |
|----------|-------|
| Eliminates monolithic conditional statements | More classes to maintain |
| Makes state transitions explicit and localized | Overkill for objects with very few states |
| Each state is open for extension independently | Context–State coupling (states need access to context) |
| Satisfies the Open/Closed Principle | |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|----------------|
| **Context** | Maintains a reference to the current State and delegates behavior |
| **State** (interface) | Declares the interface for state-specific behavior |
| **ConcreteState** | Implements behavior for a particular state of the Context |

### Collaboration

1. The **Context** forwards requests to its current **State** object.
2. A **ConcreteState** handles the request and may trigger a state transition
   by replacing the context's state object.
3. Clients interact only with the **Context**; they never see state objects.

### Class Diagram

```mermaid
classDiagram
    class Context {
        -state : unique_ptr~State~
        +request()
        +changeState(unique_ptr~State~)
    }
    class State {
        <<interface>>
        +handle(Context&)*
    }
    class ConcreteStateA {
        +handle(Context&)
    }
    class ConcreteStateB {
        +handle(Context&)
    }

    Context o--> State
    State <|-- ConcreteStateA
    State <|-- ConcreteStateB
```

---

## C++23 Notes

- **`std::variant` for closed state sets** — When the number of states is
  fixed at compile time, model the state as a `std::variant` and transitions
  with `std::visit`. This gives you exhaustiveness checking and avoids virtual
  dispatch.
- **`std::format`** — Used for clean, type-safe logging of state transitions.
- **`std::unique_ptr`** — Natural ownership model for the classic OOP version:
  the context exclusively owns the current state.

---

## Example Index

| File | What it demonstrates |
|------|----------------------|
| `examples/basic.cpp` | Classic OOP State — TCP connection with `ClosedState`, `ListeningState`, `EstablishedState` |
| `examples/variant_state.cpp` | `std::variant`-based State — traffic light cycling through `Red`, `Yellow`, `Green` |
