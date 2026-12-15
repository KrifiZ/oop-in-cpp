# map

`Map<Key, Value>` template of an associative container, used as a database of employees (`Map<ID, Employee>`)
and of library books (`Map<std::string, Book>`, the key is the title).

- Elements are kept in a singly linked list in the order they were added, allocated with `new` / `delete`. `add` and `find` are O(n), the key needs `==` and `<<`.
- Copy constructor and copy assignment make a deep copy, so changing one map never affects the other.
- No standard library containers, only `std::string`.
- `Employee` and `Book` have only public members, so their `operator<<` is an ordinary function, not a `friend`. `Map` hides its nodes, so its `operator<<` is a `friend`.

## Special cases

| Case | Behaviour |
|---|---|
| `add` with a key that is already in the map | throws `std::invalid_argument`, the stored value is **not** overwritten |
| `find` with a key that is not in the map | returns `nullptr`, nothing is inserted |

To change an existing element use the pointer returned by `find`: `library.find("Lalka")->status = Book::Borrowed;`.

## Everything in headers

`Map`, `Employee` and `Book` are all defined in headers, the only `.cpp` is `TestMap.cpp` with `main`.

- The compiler generates `Map<ID, Employee>` only when it sees both the full template definition and the concrete types, so a template has to be in a header; with the definitions in a `Map.cpp` the linker would report `undefined reference`.
- Constructors defined inside the class are implicitly `inline`. `operator<<` for `Employee` and `Book` is defined outside the class, so it is marked `inline`: without it, two `.cpp` files including the same header would each define it and the linker would report `multiple definition`.
- Compiling each `.cpp` separately and linking at the end still works: every `.o` gets its own copy of the template and `inline` functions, and the linker keeps one.

## Build & run (WSL / Linux)

```
make test       # unit tests
make valgrind   # tests under valgrind, fails on leaks/errors
```
