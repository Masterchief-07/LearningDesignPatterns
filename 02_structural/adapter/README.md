# Adapter

## Overview

The **Adapter** pattern converts the interface of an existing class into another
interface that clients expect. It lets classes work together that otherwise
couldn't because of incompatible interfaces.

Also known as **Wrapper**.

---

## When to use

- You want to reuse an existing class but its interface doesn't match the one
  you need.
- You're integrating a third-party library whose API differs from your
  abstraction.
- You need to create a reusable class that cooperates with unrelated or
  unforeseen classes.

---

## Why

| Benefits | Costs |
|----------|-------|
| Lets you reuse existing, tested code without modification | Adds an extra level of indirection |
| Decouples client code from concrete implementations | Can obscure the design if overused |
| Follows the Open/Closed Principle — add adapters, don't edit clients | Class adapter requires multiple inheritance |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Target** | The interface the client expects |
| **Adaptee** | The existing class with an incompatible interface |
| **Adapter** | Translates calls from Target to Adaptee |
| **Client** | Works through the Target interface |

### Class Adapter vs Object Adapter

- **Class adapter** — uses multiple inheritance to inherit both the Target
  interface and the Adaptee implementation. Tighter coupling, but can override
  Adaptee behavior.
- **Object adapter** — holds a reference (or pointer) to the Adaptee and
  delegates. More flexible, supports adapting subclasses of Adaptee.

> **Modern C++ recommendation:** prefer the **object adapter** (composition over
> inheritance). It composes better with `std::unique_ptr` ownership and avoids
> the diamond-of-death issues that multiple inheritance can introduce.

### Collaboration

```
Client ──▶ Target interface
               │
           Adapter ──delegates──▶ Adaptee
```

### Class Diagram

```mermaid
classDiagram
    class MediaPlayer {
        <<interface>>
        +play(filename: string) void
    }

    class VlcPlayer {
        +playVlc(filename: string) void
    }

    class VlcAdapter {
        -vlc_: unique_ptr~VlcPlayer~
        +play(filename: string) void
    }

    MediaPlayer <|.. VlcAdapter
    VlcAdapter o-- VlcPlayer
```

---

## C++23 notes

- `std::format` for clean output formatting.
- `std::unique_ptr` for owning the Adaptee inside the object adapter.
- `std::string_view` where the adapter only needs to observe strings.

---

## Example index

| File | What it demonstrates |
|------|---------------------|
| `examples/basic.cpp` | Object adapter — MediaPlayer / VlcPlayer |
