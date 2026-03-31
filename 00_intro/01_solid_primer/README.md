# SOLID Principles — A Quick Primer

The **SOLID** principles are five guidelines that make object-oriented designs
easier to understand, extend, and maintain. Design patterns lean on these
principles heavily, so a quick overview before diving into patterns is
worthwhile.

---

## S — Single Responsibility Principle (SRP)

> A class should have **one, and only one, reason to change**.

If a class handles both business logic *and* persistence, a change in the
database schema forces you to touch business code. Split responsibilities into
separate classes so each can evolve independently.

**Violation smell:** A class named `InvoiceManagerPrinterLogger`.

**How patterns help:** *Strategy* extracts interchangeable algorithms;
*Observer* separates event producers from consumers.

---

## O — Open/Closed Principle (OCP)

> Software entities should be **open for extension** but **closed for
> modification**.

You should be able to add new behaviour (a new shape, a new discount rule)
without editing existing, tested code. Achieve this through abstraction and
polymorphism.

**Violation smell:** A growing `switch`/`if-else` chain that you edit every
time a new variant appears.

**How patterns help:** *Factory Method* and *Strategy* let you add variants by
writing new classes, not modifying old ones.

---

## L — Liskov Substitution Principle (LSP)

> Subtypes must be **substitutable** for their base types without altering the
> correctness of the program.

If `Square` inherits from `Rectangle` but breaks when you independently set
width and height, the substitution is invalid. Design your hierarchies so
callers never need to know the concrete type.

**Violation smell:** A function that checks `dynamic_cast` or `typeid` to
decide what to do with a subclass.

**How patterns help:** *Template Method* and *State* define variation points
that subclasses fill in without violating the base contract.

---

## I — Interface Segregation Principle (ISP)

> Many **small, focused interfaces** are better than one large, general-purpose
> interface.

A `Printer` that also demands `scan()` and `fax()` forces simple printers to
implement stubs. Split into `Printable`, `Scannable`, and `Faxable`.

**Violation smell:** Classes that implement interface methods as empty stubs
or `throw "not supported"`.

**How patterns help:** *Adapter* bridges a narrow interface to an existing
class; *Decorator* adds capabilities without widening the base interface.

---

## D — Dependency Inversion Principle (DIP)

> Depend on **abstractions**, not on concretions.

High-level policy code should not `#include` low-level implementation headers
directly. Instead, both should depend on an abstract interface. This makes it
easy to swap implementations (e.g., swap a real database for an in-memory
test double).

**Violation smell:** A service class that constructs its own dependencies with
`new ConcreteDatabase()` inside its constructor.

**How patterns help:** *Abstract Factory* creates families of objects through
interfaces; *Strategy* injects behaviour through an abstraction.

---

## See It in Action

The `examples/solid_demo.cpp` program demonstrates the Open/Closed and
Dependency Inversion principles using a small shape-area example.
