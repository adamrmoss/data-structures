# data-structures

Header-only C++20 data structures library. Public types live in namespace `moss`. A consumer includes `moss/data-structures.hpp` or a type header and instantiates the templates.

Homepage: [https://github.com/adamrmoss/data-structures](https://github.com/adamrmoss/data-structures)

Adam R Moss  
Dietz-Moss Publishing

License: MIT. See [LICENSE](LICENSE).

## How the library works

Each public type is a header under `src/moss/`, installed as `include/moss/`. Include `moss/data-structures.hpp` for the whole library, or include the header for the type you use, for example `#include <moss/linked-list.hpp>`.

Abstract bases own the shared contract:

| Base | Role |
|---|---|
| `Object<O>` | Identity and text. The subclass supplies `equals`, `hash`, and `toString` |
| `Comparable<O>` | Ordering. Inherits `Object<O>` and derives `equals` from `compareTo` |
| `List<E>` | Ordered elements. `push`, `pop`, `unshift`, `shift`, `operator[]`, `count`, `isEmpty` |
| `Set<E>` | Distinct values. `add`, `remove`, `contains`, `count`, `isEmpty` |
| `Dictionary<K, V>` | Keys mapped to values. `operator[]`, `remove`, `contains`, `count`, `isEmpty` |

Concrete types:

| Type | Header | Notes |
|---|---|---|
| `ArrayList<E>` | `moss/array-list.hpp` | Contiguous list. Capacity starts empty, grows to 4, then doubles. `ArrayList<E>::of(...)` builds a list from arguments |
| `LinkedList<E>` | `moss/linked-list.hpp` | Doubly-linked list. Ends relink one node. `LinkedList<E>::of(...)` builds a list from arguments |
| `HashTable<K, V>` | `moss/hash-table.hpp` | Hash dictionary. Collisions chain in one bucket. First bucket count is 4, then doubles |
| `BinarySearchTree<K, V>` | `moss/binary-search-tree.hpp` | AVL dictionary. Keys stay ordered |
| `HashSet<E>` | `moss/hash-set.hpp` | Hash set backed by `HashTable`. Supports `unite`/`\|`, `intersect`/`&`, `difference`/`-` |
| `TreeSet<E>` | `moss/tree-set.hpp` | Ordered set backed by `BinarySearchTree`. Supports `unite`/`\|`, `intersect`/`&`, `difference`/`-` |
| `FiniteSet` | `moss/finite-set.hpp` | Bitset over `{0, …, n-1}`. Supports `unite`/`\|`, `intersect`/`&`, `difference`/`-`, `complement` |
| `Grid<E>` | `moss/grid.hpp` | Rectangular matrix. `auto grid = Grid<E>(rows, columns)` default-constructs every cell. `grid(row, column)` reads or writes a cell |
| `Heap<E>` | `moss/heap.hpp` | Min-heap backed by `ArrayList` |
| `String` | `moss/string.hpp` | Owned UTF-8 text. One `Character` per code point |
| `StringBuilder` | `moss/string-builder.hpp` | Accumulates `String` parts and allocates once on `toString()` |
| `Character` | `moss/character.hpp` | One Unicode code point. `decode` reads UTF-8, `encode` writes UTF-8 |
| `Number<N>` | `moss/number.hpp` | Boxed primitive such as `int` or `double` |
| `Pair<K, V>` | `moss/pair.hpp` | Key and value stored together |
| `Exception` | `moss/exception.hpp` | Failed operation. `message()` is a string literal, `toString()` returns it as `String` |
| `Input` | `moss/input.hpp` | Byte and line input stream over `stdio.h` or memory |
| `Output` | `moss/output.hpp` | Byte and text output stream over `stdio.h` or memory. `<<` writes `toString()` |

Cross-cutting functions live in Layer 4 headers:

- `moss/text.hpp`: `joinStrings`, `splitString`
- `moss/collections.hpp`: `toList`, `toSet`, `toHashSet`, `keys`, `values`, `isSubset`, `isDisjoint`, `reverse`, `concat`, `zip`, and `operator*` (Cartesian product for sets, zip for lists)

### Dependency layers

Headers form an acyclic 5-layer hierarchy:

0. **Contracts & primitives:** `object.hpp`, `comparable.hpp`, `exception.hpp`, `pair.hpp`
1. **Scalars & text building:** `character.hpp`, `string.hpp`, `number.hpp`, `string-builder.hpp`
2. **Abstract interfaces:** `list.hpp`, `set.hpp`, `dictionary.hpp`
3. **Concrete structures:** `array-list.hpp`, `linked-list.hpp`, `grid.hpp`, `finite-set.hpp`, `hash-table.hpp`, `binary-search-tree.hpp`, `heap.hpp`, `hash-set.hpp`, `tree-set.hpp`
4. **Cross-cutting & streams:** `text.hpp`, `collections.hpp`, `input.hpp`, `output.hpp`

`data-structures.hpp` includes every public header.

`HashTable` and `HashSet` keys supply `hash()` and `operator==`. `BinarySearchTree` and `TreeSet` keys supply `compareTo`. `Number`, `Character`, and `String` already do both.

A non-const dictionary `operator[]` inserts a default-constructed value when the key is absent. A const `operator[]` throws `Exception("key")` for a missing key. `remove` throws `Exception("key")` or `Exception("value")` when the entry is absent. List `operator[]` throws `Exception("index")`. Grid `operator()` throws `Exception("index")`. `pop` and `shift` on an empty list throw `Exception("empty")`. `String` rejects a null C string with `Exception("text")` and ill-formed UTF-8 with `Exception("text")`. `Character` rejects a code point outside U+0000 through U+10FFFF with `Exception("codePoint")`.

Concrete collections copy, assign, move, and move-assign. Copying through `List`, `Set`, or `Dictionary` is deleted. `ArrayList`, `LinkedList`, `HashTable`, `BinarySearchTree`, `HashSet`, `TreeSet`, `Grid`, and `String` support range-for.

```cpp
#include <moss/data-structures.hpp>

using namespace moss;

auto values = ArrayList<Number<int>>::of(1, 2);
values.push(3);

HashTable<String, Number<int>> ages;
ages["Ada"] = 36;

auto grid = Grid<int>(3, 4);
grid(1, 2) = 9;
```

A local build of this repository adds `-I` for `src` and includes `<moss/...>`.

## Use the library

A consumer needs a C++20 compiler. A CMake consumer also needs CMake 3.20 or later.

Install port `moss-data-structures` from this Git registry, then:

```cmake
find_package(moss-data-structures CONFIG REQUIRED)
target_link_libraries(app PRIVATE moss::data-structures)
```

`moss::data-structures` carries the include path and C++20. Link that target, then include `<moss/data-structures.hpp>`, or include the headers the program uses.

### vcpkg

This repository is the Git registry for port `moss-data-structures`. A consumer needs `vcpkg`, `git`, a C++20 compiler, and CMake 3.20 or later.

In the consumer project, add `vcpkg.json`:

```json
{
  "dependencies": [
    "moss-data-structures"
  ]
}
```

Add `vcpkg-configuration.json`. Set `default-registry.baseline` to a commit from [microsoft/vcpkg](https://github.com/microsoft/vcpkg). Set the moss-data-structures registry `baseline` to a commit from this repository that contains the versions database for the release you want:

```json
{
  "default-registry": {
    "kind": "git",
    "repository": "https://github.com/microsoft/vcpkg",
    "baseline": "VCPKG_BASELINE"
  },
  "registries": [
    {
      "kind": "git",
      "repository": "https://github.com/adamrmoss/data-structures",
      "baseline": "MOSS_BASELINE",
      "packages": [
        "moss-data-structures"
      ]
    }
  ]
}
```

Configure the consumer with the vcpkg toolchain, then build.

## Maintain the library

### Tests

`./tests` needs POSIX `sh`, `git`, a C++20 compiler, `pkg-config`, and `find`. It clones and bootstraps vcpkg under `./out/vcpkg` when needed, installs GoogleTest, compiles the suites into `./out/tests`, and runs them. Tests are not installed with the library.

```bash
./tests
```

### Release

The CMake project version, the vcpkg port version, the registry baseline, and the Git tag stay in step. Version `1.3.5` uses tag `v1.3.5`.

Check `origin` before choosing the next version. The local tree can lag the published tags.

```bash
git ls-remote --tags origin
```

1. Set the next unused version in `CMakeLists.txt`, `ports/moss-data-structures/vcpkg.json`, and `versions/baseline.json`.
2. Commit, tag, and push the branch and the tag. Stop if the tag push fails. `./registry` hashes whatever archive GitHub already has for that tag name.
3. Run `./registry`. The first run writes the SHA512 into `ports/moss-data-structures/portfile.cmake` and does not update `versions/`.
4. Commit that hash, then run `./registry` again. The second run writes `versions/m-/moss-data-structures.json`.
5. Commit `versions/` and push. The registry baseline is the commit that contains those files.

```bash
git add .
git commit -m "Release X.Y.Z."
git tag vX.Y.Z
git push origin HEAD
git push origin vX.Y.Z
./registry
git add .
git commit -m "Record the X.Y.Z registry hash."
./registry
git add .
git commit -m "Record the X.Y.Z registry version."
git push origin HEAD
```

`./registry` needs POSIX `sh`, `git`, `curl`, `shasum`, and `awk`. It uses the same vcpkg tree as `./tests`.
