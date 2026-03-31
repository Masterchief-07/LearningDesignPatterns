# Memento

## Overview

Memento captures and externalizes an object's internal state so that the object
can be **restored to that state later**, all without violating encapsulation.
The saved state is opaque to everyone except the originator.

## When to use

- You need undo / snapshot / checkpoint functionality.
- Direct access to an object's internals would break encapsulation.
- You want to store a history of states for rollback.

## Why

| Benefits | Costs |
|---|---|
| Preserves encapsulation — only the originator reads the memento | Can consume significant memory if states are large or frequent |
| Simplifies the originator — state save/restore is externalised | The caretaker must manage memento lifetime |
| Easy to implement multi-level undo | |

## How

### Participants / Roles

| Role | Description |
|---|---|
| **Originator** | Creates a memento of its current state; restores state from a memento |
| **Memento** | Stores the originator's internal state (opaque to others) |
| **Caretaker** | Keeps mementos but never inspects or modifies them |

### Collaboration

1. Caretaker asks the Originator to save state → receives a Memento.
2. Caretaker stores the Memento.
3. To undo, the Caretaker gives a Memento back to the Originator, which
   restores itself.

### Class Diagram

```mermaid
classDiagram
    class TextEditor {
        -content_ : string
        +type(text) void
        +save() EditorMemento
        +restore(memento) void
        +content() string
    }
    class EditorMemento {
        -content_ : string
        +content() string
    }
    class History {
        -snapshots_ : vector~EditorMemento~
        +push(memento) void
        +pop() EditorMemento
    }

    TextEditor ..> EditorMemento : creates / restores from
    History o-- EditorMemento : stores
```

## C++23 Notes

- `std::format` for clean state-change logging.
- Value semantics for the memento (a simple struct with a string) keep things
  simple — no need for pointers.
- `std::optional` can represent "no snapshot available" in more complex
  caretaker designs.

## Example Index

| File | Description |
|---|---|
| `examples/basic.cpp` | Text editor with save / undo via mementos |
