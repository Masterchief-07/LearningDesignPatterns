# Policy-Based Design

## Overview

**Policy-Based Design** composes complex behaviour from small, interchangeable
*policy classes* injected via template parameters. Each policy controls one
orthogonal aspect of the host class's behaviour (output, formatting, comparison,
allocation, etc.).

This is essentially the **Strategy pattern resolved at compile time**: instead
of a virtual interface pointer, the host class *inherits from* or *holds* the
policy as a template argument, giving the compiler full visibility for inlining
and optimization — **zero runtime overhead**.

The idiom was popularized by Andrei Alexandrescu's *Modern C++ Design* (2001)
and remains a cornerstone of high-performance, flexible C++ library design.

---

## When to Use

| Situation | Policy-Based Design helps because… |
|---|---|
| You need **configurable behaviour** with zero runtime cost | Policies are resolved at compile time — no virtual dispatch |
| Behaviour has **orthogonal dimensions** (output × format × error handling) | Each dimension is a separate policy; users mix and match |
| You write **library code** that must work for many use cases | Users supply their own policies without modifying library code |
| You want **static type safety** for combinations | Invalid policy combinations fail at compile time, not runtime |

---

## Why

### Benefits

- **Zero-cost abstraction** — the compiler inlines policy methods, producing the
  same code you would write by hand.
- **Combinatorial flexibility** — *N* output policies × *M* format policies =
  *N × M* configurations, all from a few small classes.
- **Open for extension** — users add new policies without modifying the host.

### Costs

- **Code bloat** — each unique combination of policies instantiates a new class
  template (mitigated by keeping policies small).
- **Harder to debug** — template error messages can be verbose (concepts help).
- **Compile-time only** — you cannot swap policies at runtime the way you can
  with classic Strategy.

---

## How

### Structure

```mermaid
classDiagram
    class SmartLogger~OutputPolicy, FormatPolicy~ {
        +log(string_view message)
    }
    class ConsoleOutput {
        +write(string_view text)
    }
    class FileOutput {
        +write(string_view text)
    }
    class PlainFormat {
        +format(string_view msg) string
    }
    class TimestampFormat {
        +format(string_view msg) string
    }
    SmartLogger~OutputPolicy, FormatPolicy~ ..> ConsoleOutput : OutputPolicy
    SmartLogger~OutputPolicy, FormatPolicy~ ..> FileOutput : OutputPolicy
    SmartLogger~OutputPolicy, FormatPolicy~ ..> PlainFormat : FormatPolicy
    SmartLogger~OutputPolicy, FormatPolicy~ ..> TimestampFormat : FormatPolicy
```

### Steps

1. **Identify orthogonal dimensions** of behaviour (output destination, message
   format, error handling…).
2. **Define a concept** (or informal contract) for each dimension — e.g.,
   `OutputPolicy` must have a `write(string_view)` method.
3. **Write small policy classes** that satisfy the concept.
4. **Parameterize the host class** on the policy types:
   `template <typename OutputPolicy, typename FormatPolicy>`.
5. **Inside the host**, call policy methods to compose behaviour.

---

## C++23 Notes

- **Concepts (C++20/23)** make policies self-documenting and produce clear
  compiler errors when a policy doesn't satisfy the contract.
- **`constexpr` / `consteval`** — policies can be made `constexpr` so the
  entire composition is evaluated at compile time where possible.
- **`std::format`** (C++20/23) integrates naturally into format policies.
- Policy-Based Design and **modules** work well together — policies can be
  defined in separate module partitions.

---

## Example Index

| File | What it demonstrates |
|---|---|
| `examples/basic.cpp` | `SmartLogger` with `OutputPolicy` × `FormatPolicy`, constrained by concepts |
| `examples/sorting_policies.cpp` | `Sorter` parameterized on `ComparePolicy` — ascending vs. descending |
