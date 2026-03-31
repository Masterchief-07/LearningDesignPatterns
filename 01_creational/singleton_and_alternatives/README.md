# Singleton (and Alternatives)

## Overview

The **Singleton** pattern ensures a class has exactly one instance and provides
a global point of access to it. It is probably the most well-known — and most
*misused* — design pattern.

## When to Use

- A single, truly global shared resource is required: a logger, an
  application-wide configuration store, a hardware driver handle.
- You need controlled, lazy initialisation of that resource.
- Multiple instances would cause incorrect behaviour (e.g. two loggers
  fighting over the same file handle).

## Why

| Benefits | Costs |
|----------|-------|
| Controlled access to a sole instance. | Introduces hidden, global state. |
| Lazy initialisation — created only when first needed. | Makes unit testing harder (hard to mock or replace). |
| Simpler than passing a reference through every layer. | Violates the Single Responsibility Principle (manages its own lifetime *and* its business logic). |
| Thread-safe with Meyers' singleton in C++11 and later. | Tight coupling — every user depends on the concrete class. |

## Warnings and Alternatives

Singletons are convenient but carry real costs:

1. **Hidden dependencies** — code that calls `Singleton::instance()` has an
   invisible dependency that does not appear in its constructor or parameters.
2. **Testing friction** — you cannot easily swap the singleton for a test
   double; every test shares the same global state.
3. **Breaks SRP** — the class controls its own lifetime policy in addition to
   its actual responsibility.

### Preferred alternatives

| Alternative | How it works |
|-------------|-------------|
| **Dependency Injection** | Create the object in `main()` and pass it (by reference or pointer) to whoever needs it. Dependencies are explicit and swappable. |
| **Monostate pattern** | All instances share the same static data but look like normal objects — no special `instance()` method. |
| **Passing references explicitly** | The simplest option: just thread a `Logger&` through the call chain. Verbose but transparent. |

Reach for a Singleton only when the alternatives would be genuinely impractical.

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Singleton** | Stores the single instance, provides a static `instance()` accessor, makes the constructor private. |

### Collaboration

1. Client calls `Singleton::instance()`.
2. On the first call, the static local is constructed.
3. All subsequent calls return the same instance.

### Meyers' Singleton (C++11+)

```cpp
class Singleton {
public:
    static Singleton& instance() {
        static Singleton s;   // thread-safe since C++11
        return s;
    }
private:
    Singleton() = default;
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};
```

The C++ standard guarantees that a function-local `static` variable is
initialised exactly once, even when multiple threads call the function
concurrently. No manual locking is needed.

## C++23 Notes

- Meyers' singleton remains the idiomatic C++ approach — no changes in C++23.
- `std::format` and `std::string_view` keep the logging API clean.
- Prefer dependency injection (see `examples/dependency_injection.cpp`) to
  make code testable and explicit.

## Example Index

| File | What it shows |
|------|---------------|
| `examples/basic.cpp` | Meyers' singleton Logger used from two modules. |
| `examples/dependency_injection.cpp` | The recommended alternative — Logger injected into a Service via constructor. |
