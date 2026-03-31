# What Are Design Patterns?

## Definition

A **design pattern** is a reusable, general solution to a commonly occurring
problem in object-oriented software design. Patterns are not finished code you
copy-paste — they are *templates* that describe how to structure classes and
objects to solve a specific kind of problem.

The idea was popularised by the 1994 book
*Design Patterns: Elements of Reusable Object-Oriented Software*, written by
Erich Gamma, Richard Helm, Ralph Johnson, and John Vlissides — collectively
known as the **Gang of Four (GoF)**. The book catalogued 23 patterns that keep
showing up across vastly different projects and languages.

## Common Myths

| Myth | Reality |
|------|---------|
| "Patterns are boilerplate code." | They are conceptual blueprints, not snippets. The implementation varies by language and context. |
| "Patterns are language features." | Languages may make a pattern easier (or unnecessary), but patterns exist at the *design* level, not the syntax level. |
| "You should always use a pattern." | A pattern applied where it isn't needed adds complexity for no benefit. |

## When Patterns Help

- **Recurring structural problems** — You notice the same tangled dependency or
  rigid if/else chain across multiple projects. A pattern gives you a proven
  way out.
- **Team communication** — Saying "let's use a Strategy here" is faster and
  less ambiguous than describing the full class hierarchy from scratch. Patterns
  create a *shared vocabulary*.
- **Flexibility and extensibility** — Patterns decouple code so that adding a
  new variant (shape, payment method, notification channel…) doesn't require
  modifying existing, tested code.

## When to Avoid Patterns

- **Over-engineering simple code** — If a plain function or a single class does
  the job, don't wrap it in three layers of abstraction.
- **Forcing a pattern where none fits** — Not every problem maps to a named
  pattern. Trying to force one leads to convoluted code that is harder to read
  than the "messy" version.

A good rule of thumb: *let the problem ask for a pattern*, rather than looking
for a problem to justify one.

## Brief History

1. **Christopher Alexander** (1977) — An architect who introduced the idea of
   *pattern languages* for designing buildings and towns. Each pattern captured
   a recurring problem in architecture and its proven solution.
2. **Kent Beck & Ward Cunningham** (1987) — First applied Alexander's ideas to
   software, presenting patterns for Smalltalk UI design.
3. **Gang of Four** (1994) — Formalised 23 object-oriented design patterns in
   their seminal book, making patterns a mainstream concept in software
   engineering.

## What's Next

In the `examples/` folder you'll find two small programs:

- **`before_pattern.cpp`** — messy code with a big if/else chain.
- **`after_pattern.cpp`** — the same logic refactored with a simple Factory
  Method (just a teaser — the full pattern is covered later in the course).
