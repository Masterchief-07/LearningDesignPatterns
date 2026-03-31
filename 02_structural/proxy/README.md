# Proxy

## Overview

The **Proxy** pattern provides a surrogate or placeholder for another object to
control access to it. The proxy has the same interface as the real subject, so
clients can't tell the difference — but behind the scenes the proxy can add
lazy initialization, access control, logging, caching, and more.

---

## When to use

- **Virtual proxy (lazy loading):** the real object is expensive to create and
  you want to delay that cost until the object is actually used.
- **Protection proxy:** you need to control access based on permissions.
- **Logging / auditing proxy:** you want to record every access to an object.
- **Remote proxy:** the real object lives in a different address space or
  machine and the proxy handles communication.

---

## Why

| Benefits | Costs |
|----------|-------|
| Controls access without changing the real subject | Adds a layer of indirection (slight overhead) |
| Can introduce lazy init, caching, or logging transparently | Response time may increase for the first call (virtual proxy) |
| Open/Closed Principle — new proxies don't modify existing code | More classes to maintain |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Subject** | Declares the common interface for RealSubject and Proxy |
| **RealSubject** | Defines the real object that the proxy represents |
| **Proxy** | Maintains a reference to the RealSubject, controls access, and may create it on demand |

### Collaboration

The Proxy receives a client request, performs its added responsibility
(lazy init, logging, access check …), then forwards the request to the
RealSubject.

### Class Diagram

```mermaid
classDiagram
    class Image {
        <<interface>>
        +display() void
    }

    class HighResImage {
        -filename_: string
        -loadFromDisk() void
        +display() void
    }

    class ImageProxy {
        -filename_: string
        -image_: unique_ptr~HighResImage~
        +display() void
    }

    Image <|.. HighResImage
    Image <|.. ImageProxy
    ImageProxy o-- HighResImage : lazy creates
```

### Proxy types at a glance

| Type | What it adds |
|------|-------------|
| Virtual | Defers creation of expensive objects |
| Protection | Checks access permissions |
| Logging | Records method calls |
| Caching | Returns cached results to avoid redundant work |
| Remote | Handles network communication |

---

## C++23 notes

- `std::unique_ptr` for the lazy-initialized RealSubject in a virtual proxy.
- `std::format` for formatted logging.
- `std::optional` could hold optional cached state in a caching proxy.

---

## Example index

| File | What it demonstrates |
|------|---------------------|
| `examples/basic.cpp` | Virtual proxy — lazy-loading HighResImage |
| `examples/logging_proxy.cpp` | Logging proxy — wraps a Database interface |
