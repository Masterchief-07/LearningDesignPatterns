# Observer

## Overview

Observer defines a **one-to-many dependency** between objects so that when one
object (the *subject*) changes state, all its dependents (the *observers*) are
notified and updated automatically.

## When to use

- Changes in one object must trigger updates in others, and the number of
  dependents is not known at compile time.
- An object should notify other objects without making assumptions about who
  they are.
- You want to add or remove observers at runtime.

## Why

| Benefits | Costs |
|---|---|
| Loose coupling — subject knows only the observer interface | Unexpected update cascades if observers trigger further changes |
| Easy to add/remove observers at runtime | Order of notification is generally undefined |
| Supports broadcast communication | Memory-leak risk if observers forget to unsubscribe |

## How

### Participants / Roles

| Role | Description |
|---|---|
| **Subject** | Maintains a list of observers; provides subscribe / unsubscribe / notify |
| **Observer** | Defines the update interface |
| **ConcreteSubject** | Stores state of interest; sends notifications when state changes |
| **ConcreteObserver** | Implements the update interface to stay in sync with the subject |

### Collaboration

1. ConcreteObservers subscribe to the Subject.
2. When the Subject's state changes, it calls `notify()`.
3. `notify()` iterates over all registered observers and calls `update()`.
4. Each observer pulls or receives the new state.

### Class Diagram

```mermaid
classDiagram
    class WeatherStation {
        -temperature_ : float
        -humidity_ : float
        -observers_ : vector~WeatherObserver*~
        +subscribe(observer) void
        +unsubscribe(observer) void
        +notify() void
        +setData(temp, hum) void
    }
    class WeatherObserver {
        <<interface>>
        +update(temp, humidity) void
    }
    class PhoneDisplay {
        +update(temp, humidity) void
    }
    class WindowDisplay {
        +update(temp, humidity) void
    }

    WeatherStation --> WeatherObserver : notifies
    WeatherObserver <|.. PhoneDisplay
    WeatherObserver <|.. WindowDisplay
```

## C++23 Notes

- `std::format` produces clean, readable notification messages.
- The functional variant replaces the interface with `std::function<void(float, float)>`,
  showing how lambdas can act as lightweight observers.
- Raw non-owning pointers for the observer list are fine when observers
  outlive the subject (the common case).

## Example Index

| File | Description |
|---|---|
| `examples/basic.cpp` | Classic OOP observer — weather station with display objects |
| `examples/functional_observer.cpp` | Functional variant — observers as `std::function` / lambdas |
