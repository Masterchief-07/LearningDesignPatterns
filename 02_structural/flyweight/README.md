# Flyweight

## Overview

The **Flyweight** pattern uses sharing to support large numbers of fine-grained
objects efficiently. Instead of each object storing all of its data, the shared
(**intrinsic**) state is factored out into a flyweight object that many
contexts reference, while the unique (**extrinsic**) state is kept by the
client or passed in at call time.

---

## When to use

- An application uses a large number of objects that are mostly similar.
- Storage costs are high because of the sheer quantity of objects.
- Most object state can be made extrinsic (moved outside the object).
- Many groups of objects can be replaced by relatively few shared objects once
  extrinsic state is removed.

---

## Why

| Benefits | Costs |
|----------|-------|
| Dramatically reduces memory usage when many objects share state | Increased complexity — must separate intrinsic/extrinsic state |
| Shared objects can be cached and reused | Run-time cost of computing or passing extrinsic state |
| Fewer allocations → less GC / heap pressure | Flyweight objects must be immutable (or at least treated as shared) |

---

## How

### Participants / Roles

| Role | Responsibility |
|------|---------------|
| **Flyweight** | Stores intrinsic (shared) state; accepts extrinsic state via method parameters |
| **FlyweightFactory** | Creates and caches flyweight objects; returns existing ones when possible |
| **Client** | Maintains extrinsic state and passes it to the flyweight when needed |

### Collaboration

1. The client asks the FlyweightFactory for a flyweight with certain intrinsic
   properties (e.g., font + size + color).
2. The factory either returns an existing cached flyweight or creates a new one.
3. The client stores extrinsic state (e.g., character position) and passes it
   to the flyweight's operations at call time.

### Class Diagram

```mermaid
classDiagram
    class CharacterStyle {
        -font_: string
        -size_: int
        -color_: string
        +render(ch: char, row: int, col: int) void
    }

    class CharacterStyleFactory {
        -cache_: unordered_map~string, shared_ptr~CharacterStyle~~
        +get(font: string, size: int, color: string) shared_ptr~CharacterStyle~
        +cacheSize() size_t
    }

    class Character {
        -ch_: char
        -row_: int
        -col_: int
        -style_: shared_ptr~CharacterStyle~
    }

    CharacterStyleFactory --> CharacterStyle : creates/caches
    Character o-- CharacterStyle : shares
```

---

## C++23 notes

- `std::shared_ptr` for shared flyweight ownership.
- `std::unordered_map` as the flyweight cache.
- `std::format` for building cache keys and output.

---

## Example index

| File | What it demonstrates |
|------|---------------------|
| `examples/basic.cpp` | Text editor — shared CharacterStyles across a document |
