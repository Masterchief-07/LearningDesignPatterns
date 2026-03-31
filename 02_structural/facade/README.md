# Facade

## Overview

The **Facade** pattern provides a unified, simplified interface to a set of
interfaces in a subsystem. It defines a higher-level interface that makes the
subsystem easier to use, without hiding the subsystem classes for clients that
need fine-grained control.

---

## When to use

- A subsystem has grown complex and clients are coupling to many of its
  internal classes.
- You want to layer your subsystems — a facade defines the entry point for each
  level.
- You want to reduce dependencies between clients and the subsystem.

---

## Why

| Benefits | Costs |
|----------|-------|
| Shields clients from subsystem complexity | The facade can become a "god object" if you put too much logic in it |
| Promotes weak coupling between subsystem and clients | Doesn't prevent clients from using subsystem classes directly if they need to |
| Easier on-boarding — newcomers learn the facade first | |

### Facade vs Adapter

| | Facade | Adapter |
|-|--------|---------|
| **Intent** | Simplify a complex subsystem | Make an incompatible interface compatible |
| **Scope** | Wraps many classes | Wraps one class |
| **New interface?** | Yes (simpler) | Yes (different) |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Facade** | Knows which subsystem classes are responsible for a request; delegates client requests to appropriate objects |
| **Subsystem classes** | Implement subsystem functionality; unaware of the facade |
| **Client** | Interacts with the facade instead of calling subsystem classes directly |

### Collaboration

The client calls simple methods on the Facade. The Facade translates those
calls into the correct sequence of operations across multiple subsystem objects.

### Class Diagram

```mermaid
classDiagram
    class HomeTheaterFacade {
        -amp_: Amplifier
        -dvd_: DVDPlayer
        -projector_: Projector
        -lights_: Lights
        +watchMovie(title: string) void
        +endMovie() void
    }

    class Amplifier {
        +on() void
        +off() void
        +setVolume(level: int) void
    }

    class DVDPlayer {
        +on() void
        +off() void
        +play(title: string) void
        +stop() void
    }

    class Projector {
        +on() void
        +off() void
        +wideScreenMode() void
    }

    class Lights {
        +on() void
        +off() void
        +dim(level: int) void
    }

    HomeTheaterFacade --> Amplifier
    HomeTheaterFacade --> DVDPlayer
    HomeTheaterFacade --> Projector
    HomeTheaterFacade --> Lights
```

---

## C++23 notes

- `std::format` for readable subsystem log messages.
- Subsystem objects owned directly (value semantics) or via `std::unique_ptr`
  if they are polymorphic.

---

## Example index

| File | What it demonstrates |
|------|---------------------|
| `examples/basic.cpp` | Home theater facade orchestrating Amplifier, DVD, Projector, Lights |
