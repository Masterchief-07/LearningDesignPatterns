# Bridge

## Overview

The **Bridge** pattern decouples an abstraction from its implementation so the
two can vary independently. Instead of a monolithic inheritance tree, you split
the hierarchy into two dimensions — the *abstraction* (what the client sees)
and the *implementation* (how it's done) — linked by a bridge (a pointer or
reference).

---

## When to use

- You want to avoid a permanent binding between an abstraction and its
  implementation (e.g., to switch implementations at run time).
- Both abstractions and implementations should be extensible through
  subclassing, and you'd otherwise face a class explosion (M × N combinations).
- A change in the implementation should have no impact on client code.

---

## Why

| Benefits | Costs |
|----------|-------|
| Avoids class explosion (M + N instead of M × N) | Adds indirection, slightly more complex design |
| Hides implementation details from clients | Requires up-front identification of the two dimensions |
| Abstractions and implementations evolve independently | |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Implementor** | Defines the interface for implementation classes |
| **ConcreteImplementor** | Provides a concrete implementation (e.g., TV, Radio) |
| **Abstraction** | Maintains a reference to an Implementor; defines the high-level interface |
| **RefinedAbstraction** | Extends the Abstraction with richer operations |

### Collaboration

The Abstraction delegates work to the Implementor object it holds. Clients
interact only with the Abstraction; they never see the Implementor directly.

```
Client ──▶ Abstraction ──bridge──▶ Implementor
                │                        │
        RefinedAbstraction        ConcreteImplementors
```

### Class Diagram

```mermaid
classDiagram
    class Device {
        <<interface>>
        +powerOn() void
        +powerOff() void
        +setVolume(vol: int) void
        +volume() int
        +isOn() bool
    }

    class TV {
        +powerOn() void
        +powerOff() void
        +setVolume(vol: int) void
    }

    class Radio {
        +powerOn() void
        +powerOff() void
        +setVolume(vol: int) void
    }

    class RemoteControl {
        #device_: unique_ptr~Device~
        +togglePower() void
        +volumeUp() void
        +volumeDown() void
    }

    class AdvancedRemote {
        +mute() void
    }

    Device <|.. TV
    Device <|.. Radio
    RemoteControl o-- Device
    RemoteControl <|-- AdvancedRemote
```

---

## C++23 notes

- `std::unique_ptr<Device>` for the bridge reference — clear ownership.
- `std::format` for formatted output.
- `std::clamp` to keep volume in a safe range.

---

## Example index

| File | What it demonstrates |
|------|---------------------|
| `examples/basic.cpp` | Remote control + device bridge |
