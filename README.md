# data-structures

Header-only C++20 data structures library. Public types live in namespace `moss`. A consumer includes a header and instantiates the templates. There is no binary to link.

Homepage: [https://github.com/adamrmoss/data-structures](https://github.com/adamrmoss/data-structures)

Adam R Moss  
Dietz-Moss Publishing

License: MIT. See [LICENSE](LICENSE).

## How the library works

Each public type is a header under `src/moss/`, installed as `include/moss/`. Include the header for the type you use, for example `#include <moss/linked-list.hpp>`.

Abstract bases own the shared contract:

| Base | Role |
|---|---|
| `List<E>` | Ordered elements. `push`, `pop`, `unshift`, `shift`, `operator[]`, `count`, `isEmpty` |
| `Set<E>` | Distinct values. `add`, `remove`, `contains`, `toList`, `count`, `isEmpty` |
| `Dictionary<K, V>` | Keys mapped to values. `operator[]`, `remove`, `contains`, `toList`, `count`, `isEmpty` |
| `Comparable<C>` | Ordering and `hash`. The subclass supplies `compareTo` and `hash` |

Concrete types:

| Type | Header | Notes |
|---|---|---|
| `ArrayList<E>` | `moss/array-list.hpp` | Contiguous list. Capacity starts empty, grows to 4, then doubles. `ArrayList<E>::of(...)` builds a list from arguments |
| `LinkedList<E>` | `moss/linked-list.hpp` | Doubly-linked list. Ends relink one node. `LinkedList<E>::of(...)` builds a list from arguments |
| `HashTable<K, V>` | `moss/hash-table.hpp` | Hash dictionary. Collisions chain in one bucket. First bucket count is 4, then doubles |
| `BinarySearchTree<K, V>` | `moss/binary-search-tree.hpp` | AVL dictionary. Keys stay ordered. `toList` walks in key order |
| `HashSet<E>` | `moss/hash-set.hpp` | Hash set backed by `HashTable` |
| `TreeSet<E>` | `moss/tree-set.hpp` | Ordered set backed by `BinarySearchTree` |
| `String` | `moss/string.hpp` | Owned UTF-8 text. One `Character` per code point |
| `Character` | `moss/character.hpp` | One Unicode code point. `decode` reads UTF-8, `encode` writes UTF-8 |
| `Number<N>` | `moss/number.hpp` | Boxed primitive such as `int` or `double` |
| `Pair<K, V>` | `moss/pair.hpp` | Key and value stored together |
| `Exception` | `moss/exception.hpp` | Failed operation. `message()` is a string literal |

`HashTable` and `HashSet` keys supply `hash()` and `operator==`. `BinarySearchTree` and `TreeSet` keys supply `compareTo`. `Number`, `Character`, and `String` already do both.

A non-const dictionary `operator[]` inserts a default-constructed value when the key is absent. A const `operator[]` throws `Exception("key")` for a missing key. `remove` throws `Exception("key")` or `Exception("value")` when the entry is absent. List `operator[]` throws `Exception("index")`. `pop` and `shift` on an empty list throw `Exception("empty")`. `String` rejects a null C string with `Exception("text")` and ill-formed UTF-8 with `Exception("text")`. `Character` rejects a code point outside U+0000 through U+10FFFF with `Exception("codePoint")`.

Concrete collections copy, assign, move, and move-assign. Copying through `List`, `Set`, or `Dictionary` is deleted. `ArrayList`, `LinkedList`, `HashTable`, `BinarySearchTree`, `HashSet`, `TreeSet`, and `String` support range-for.

```cpp
#include <moss/array-list.hpp>
#include <moss/hash-table.hpp>
#include <moss/number.hpp>
#include <moss/string.hpp>

using namespace moss;

ArrayList<Number<int>> values = ArrayList<Number<int>>::of(Number<int>(1), Number<int>(2));
values.push(Number<int>(3));

HashTable<String, Number<int>> ages;
ages[String("Ada")] = Number<int>(36);
```

This checkout lives at `/Volumes/Projects/data-structures`. From that tree, a local build adds `-I /Volumes/Projects/data-structures/src` and includes `<moss/...>`.

## Command-line dependencies

Using the installed headers:

- A C++20 compiler
- CMake 3.20 or later, when the consumer project uses `find_package`

Installing from this Git registry:

- `vcpkg`
- `git`
- A C++20 compiler
- CMake 3.20 or later

Running `./tests` from `/Volumes/Projects/data-structures`:

- POSIX `sh`
- `git`
- `g++` with C++20
- `pkg-config`
- `find`
- GoogleTest, which `./tests` installs through vcpkg

When `VCPKG_ROOT` is unset, `./tests` clones the public vcpkg registry into `./out/vcpkg`. When that tree has no `vcpkg` binary, `./tests` runs `bootstrap-vcpkg.sh` there and invokes `./out/vcpkg/vcpkg`.

Running `./registry` after tag `v1.0.0` is on GitHub:

- POSIX `sh`
- `git`
- `curl`
- `shasum`
- `awk`

When `VCPKG_ROOT` is unset, `./registry` uses `./out/vcpkg`, the same clone `./tests` creates, and bootstraps that tree when the `vcpkg` binary is missing.

## Install with vcpkg

This repository is the Git registry for port `moss-data-structures`. In the consumer project, add `vcpkg.json`:

```json
{
    "dependencies": [
        "moss-data-structures"
    ]
}
```

Add `vcpkg-configuration.json`. Replace `BASELINE` with the registry commit that contains the versions database for the release you want:

```json
{
    "default-registry": {
        "kind": "git",
        "repository": "https://github.com/microsoft/vcpkg",
        "baseline": "BASELINE"
    },
    "registries": [
        {
            "kind": "git",
            "repository": "https://github.com/adamrmoss/data-structures",
            "baseline": "BASELINE",
            "packages": [
                "moss-data-structures"
            ]
        }
    ]
}
```

Put a [microsoft/vcpkg](https://github.com/microsoft/vcpkg) commit in `default-registry.baseline`. Put a commit from this repository in the moss-data-structures registry `baseline`.

Then configure the consumer with the vcpkg toolchain and:

```cmake
find_package(moss-data-structures CONFIG REQUIRED)
target_link_libraries(app PRIVATE moss::data-structures)
```

`moss::data-structures` carries the include path and C++20. Link that target, then `#include <moss/linked-list.hpp>`.

## Tests

From `/Volumes/Projects/data-structures`:

```bash
./tests
```

That script compiles the GoogleTest suites into `./out/tests` and runs them. Tests are not installed with the library.

## Release

Version `1.0.0` is the CMake project version and the vcpkg port version. The matching Git tag is `v1.0.0`.

1. Commit the `1.0.0` tree.
2. Tag `v1.0.0` and push the tag to `origin`.
3. Run `./registry` from `/Volumes/Projects/data-structures`. The first run writes the archive SHA512 into `ports/moss-data-structures/portfile.cmake`.
4. Commit that portfile.
5. Run `./registry` again. That run updates `versions/`.
6. Commit `versions/`. The registry baseline is that commit.
