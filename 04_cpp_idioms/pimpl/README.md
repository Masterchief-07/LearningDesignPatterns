# Pimpl (Pointer to Implementation)

## Overview

The **Pimpl** idiom (also known as the *compiler firewall* or *opaque pointer*)
hides a class's implementation details behind a pointer to a forward-declared
inner type. The public header exposes only the interface; all data members and
private helpers live in a separate `Impl` struct defined in the `.cpp` file.

This is one of the most widely used C++ idioms and has no direct equivalent in
languages with separate interface/implementation compilation (like Java or C#),
because in C++ the header must normally declare every data member.

---

## When to Use

| Situation | Pimpl helps because… |
|---|---|
| Changing a private member triggers recompilation of every file that includes the header | Only the `.cpp` needs recompiling |
| You ship a shared library and need **ABI stability** | The public class's size never changes |
| Your implementation pulls in heavy third-party headers | Those headers stay out of your public API |
| You want to keep a header minimal and self-documenting | Only the public interface is visible |

---

## Why

### Benefits

- **Faster incremental builds** — private changes don't ripple through the
  include graph.
- **Stable ABI** — adding/removing private members doesn't change the class
  layout, so shared libraries stay binary-compatible.
- **Clean public headers** — no implementation types leak into consumer code.

### Costs

- **Extra indirection** — every method call goes through a pointer. Usually
  negligible, but avoid on hot inner loops.
- **Heap allocation** — the `Impl` is typically heap-allocated via
  `std::unique_ptr`.
- **Boilerplate** — you must manually delegate each public method to the `Impl`.

---

## How

### Structure

```mermaid
classDiagram
    class Widget {
        -unique_ptr~Impl~ impl_
        +setTitle(string_view)
        +setWidth(int)
        +draw()
    }
    class Widget_Impl {
        -string title_
        -int width_
    }
    Widget --> Widget_Impl : owns via unique_ptr
```

### Steps

1. **Forward-declare** a nested `struct Impl` (or `class Impl`) inside the
   public class header.
2. **Hold** a `std::unique_ptr<Impl>` as the sole private data member.
3. **Define** the `Impl` struct in the `.cpp` file with all real data members.
4. **Implement** the public class's constructor, destructor, copy/move
   operations, and every public method in the `.cpp`, delegating to `impl_->`.
5. **Declare the destructor** in the header (even if defaulted) — the
   `unique_ptr` destructor needs to see the complete `Impl` type, which is
   only available in the `.cpp`.

> **Real-world layout:**
>
> ```
> widget.hpp   — Widget class with forward-declared Impl, unique_ptr<Impl>
> widget.cpp   — struct Widget::Impl { ... }; all Widget method bodies
> ```
>
> The example below is a single file for simplicity, but the separation is
> clearly marked with comments.

---

## C++23 Notes

- Pimpl remains useful even when using **C++20/23 modules** — modules reduce
  recompilation in many cases, but Pimpl still gives you ABI stability and
  third-party header isolation.
- `std::unique_ptr` is the standard ownership type for the `Impl` pointer.
- If you need value semantics (copyable Pimpl), you can wrap the pointer in
  a small value-semantic wrapper or manually implement copy operations.

---

## Example Index

| File | What it demonstrates |
|---|---|
| `examples/basic.cpp` | A `Widget` class with Pimpl — `setTitle`, `setWidth`, `draw` |
