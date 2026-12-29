# Cursor Rules Index

Project rules live in `.cursor/rules/`. Every rule here is `alwaysApply: true`.

| File | Description |
|------|-------------|
| `agent-decision-guardrails.mdc` | Smallest fix, match existing patterns, honor stated constraints |
| `browser-windows.mdc` | Never open or drive a browser |
| `classic-oo.mdc` | Inheritance, plain type names, no `I` prefix |
| `collaborative-workflow.mdc` | Work with the user; design before code; finish the requested work |
| `cpp-standards.mdc` | C++20, `moss`, Java-style names and contracts, C++ initialization and ownership, whole-namespace imports, ToC ordering, `auto` when the type is obvious, Allman, `this->` |
| `documentation-standards.mdc` | Doxygen contract comments and step comments in method bodies |
| `domain-decomposition.mdc` | No `Helper`, `Util`, or `Extensions` |
| `error-ownership-and-recovery.mdc` | Fix generated-code failures; the user runs the compiler |
| `general-guidelines.mdc` | Layout, paths, editor, index of the other rules |
| `library-boundary.mdc` | C substrate, `new` / `delete`, moss replaces the C++ standard library |
| `one-aggregate-per-file.mdc` | Kebab-case header per aggregate root |
| `shell-commands.mdc` | Name `./tests` for a check; never run commands |
| `testing.mdc` | GoogleTest under `test/`; every feature ships with tests |

## Layout

```
src/moss/linked-list.hpp       public header, installed as include/moss/linked-list.hpp
test/linked-list-tests.cpp     GoogleTest, not installed
```

Consumers include `<moss/linked-list.hpp>` and link an interface target that carries the include path and C++20.
