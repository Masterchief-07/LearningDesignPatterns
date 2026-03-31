# Type Erasure

## Overview

**Type erasure** is a technique that lets you store objects of *unrelated types*
behind a single, uniform interface — without requiring those types to share a
common base class. The calling code works with a value-like wrapper; the wrapper
internally uses a virtual-dispatch mechanism to forward calls to the real object.

You already use type erasure every day: `std::function`, `std::any`, and
`std::move_only_function` are all type-erased wrappers in the standard library.

---

## When to Use

| Situation | Type erasure helps because… |
|---|---|
| You want runtime polymorphism **without** forcing an inheritance hierarchy | Types remain independent; no base class needed |
| You need to store heterogeneous objects in **one container** | `vector<Animal>` instead of `vector<unique_ptr<AnimalBase>>` |
| You want to work with types **you don't own** | You can wrap third-party or built-in types |
| You want **value semantics** for polymorphic objects | The wrapper can be copyable/movable like a regular value |

---

## Why

### Benefits

- **Decouples interface from hierarchy** — any type that satisfies the required
  operations can participate, even retroactively.
- **Value semantics** — the wrapper owns the erased object and can be copied,
  moved, and stored in containers directly.
- **No intrusive changes** — wrapped types need zero modification.

### Costs

- **Heap allocation** — the inner object is typically heap-allocated (small
  buffer optimization can mitigate this).
- **Virtual dispatch** — there is a runtime indirection cost per call, similar
  to classic polymorphism.
- **More boilerplate** — you must write the Concept/Model scaffolding for each
  new erased interface.

---

## How

### Structure

```mermaid
classDiagram
    class Animal {
        +speak() string
    }
    class Concept {
        <<interface>>
        +speak() string*
    }
    class Model~T~ {
        -T obj_
        +speak() string
    }
    Animal --> Concept : unique_ptr
    Concept <|-- Model~T~ : implements
    note for Model~T~ "T can be Dog, Cat, or\nany type with speak()"
```

### Steps

1. **Define the wrapper** (`Animal`) with the public API you want (`speak()`).
2. **Create an abstract base** (`Concept`) inside the wrapper with pure virtual
   methods matching the public API.
3. **Create a templated derived class** (`Model<T>`) that holds a `T` and
   implements the virtual methods by forwarding to `T`'s member functions.
4. **The wrapper's constructor** takes any `T`, wraps it in a `Model<T>`, and
   stores a `unique_ptr<Concept>`.
5. **Public methods** on the wrapper delegate to the `Concept` pointer.

### Standard Library Examples

| Wrapper | What it erases |
|---|---|
| `std::function<R(Args...)>` | Any callable with the matching signature |
| `std::any` | Any copyable type (no interface requirements) |
| `std::move_only_function` | Any move-only callable (C++23) |

---

## C++23 Notes

- **`std::move_only_function`** (C++23) is a type-erased callable wrapper that
  doesn't require the stored callable to be copyable — perfect for wrapping
  move-only lambdas.
- Concepts (C++20) can constrain the `Model` constructor to give clear errors
  when a type doesn't satisfy the erased interface.
- Type erasure remains essential even with modules — modules don't provide
  runtime polymorphism.

---

## Example Index

| File | What it demonstrates |
|---|---|
| `examples/basic.cpp` | `Animal` wrapper — erases `Dog`, `Cat` with `speak()` |
| `examples/function_erasure.cpp` | `std::function` as a standard type-erasure example |
