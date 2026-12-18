# Cursor Rules Index

Project rules live in `.cursor/rules/`. Every rule here is `alwaysApply: true`.

| File | Description |
|------|-------------|
| `agent-decision-guardrails.mdc` | Smallest fix, match existing patterns, honor stated constraints |
| `browser-windows.mdc` | Never open or drive a browser |
| `classic-oo.mdc` | Inheritance, plain type names, no `I` prefix |
| `collaborative-workflow.mdc` | Design before code; one slice at a time |
| `cpp-standards.mdc` | C++20, `moss`, Java-style casing, Allman, `this->`, `auto` |
| `documentation-standards.mdc` | Doxygen contract comments and step comments in method bodies |
| `domain-decomposition.mdc` | No `Helper`, `Util`, or `Extensions` |
| `error-ownership-and-recovery.mdc` | Fix generated-code failures; the user runs the compiler |
| `general-guidelines.mdc` | Layout, paths, editor, index of the other rules |
| `library-boundary.mdc` | C substrate, `new` / `delete`, moss replaces the C++ standard library |
| `one-type-per-file.mdc` | Kebab-case header per primary type |
| `shell-commands.mdc` | Propose `cmake`, `git`, `vcpkg`, and `ctest`; never run them |
| `testing.mdc` | GoogleTest under `test/` |

## Layout

```
src/moss/linked-list.hpp       public header, installed as include/moss/linked-list.hpp
test/linked-list-tests.cpp     GoogleTest, not installed
```

Consumers include `<moss/linked-list.hpp>` and link an interface target that carries the include path and C++20.
