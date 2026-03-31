# Command

## Overview

Command encapsulates a request as an object, letting you parameterize clients
with different requests, queue or log requests, and support undoable operations.

## When to use

- You need **undo / redo** functionality.
- You want to queue, schedule, or log operations.
- You need macro recording (composing a sequence of operations).
- You want to decouple the object that invokes an operation from the one that
  knows how to perform it.

## Why

| Benefits | Costs |
|---|---|
| Decouples invoker from receiver | Adds a class per command |
| Easy to add new commands without changing existing code | Can increase memory use if history grows |
| Supports undo/redo, queueing, and logging | Undo logic can be non-trivial for complex operations |

## How

### Participants / Roles

| Role | Description |
|---|---|
| **Command** | Declares the interface (`execute()`, optionally `undo()`) |
| **ConcreteCommand** | Implements execute/undo; binds a receiver to an action |
| **Receiver** | Knows how to perform the actual work |
| **Invoker** | Stores commands, triggers `execute()`, manages history for undo |
| **Client** | Creates concrete commands and configures them with a receiver |

### Collaboration

1. Client creates a ConcreteCommand and binds it to a Receiver.
2. Client passes the command to the Invoker.
3. Invoker calls `execute()` on the command (and pushes it to history).
4. On undo, the Invoker pops the last command and calls `undo()`.

### Class Diagram

```mermaid
classDiagram
    class Command {
        <<interface>>
        +execute() void
        +undo() void
    }
    class InsertTextCommand {
        -position : size_t
        -text : string
        +execute() void
        +undo() void
    }
    class DeleteTextCommand {
        -position : size_t
        -length : size_t
        -deleted : string
        +execute() void
        +undo() void
    }
    class TextDocument {
        -content : string
        +insert(pos, text) void
        +erase(pos, len) string
        +str() string
    }
    class Editor {
        -history : vector~unique_ptr~Command~~
        +executeCommand(cmd) void
        +undo() void
    }

    Command <|.. InsertTextCommand
    Command <|.. DeleteTextCommand
    InsertTextCommand --> TextDocument
    DeleteTextCommand --> TextDocument
    Editor --> Command : stores / invokes
```

## C++23 Notes

- `std::format` for readable logging of each execute/undo step.
- `std::unique_ptr<Command>` in the history vector expresses clear ownership.
- `std::string::insert` / `erase` serve as the Receiver's operations — no need
  to wrap them further in a toy example.

## Example Index

| File | Description |
|---|---|
| `examples/basic.cpp` | Text editor with insert, delete, and undo support |
