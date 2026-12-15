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

## Compiling each file separately

It works, and the makefile does exactly that: every `.cpp` is compiled to a `.o` and they are linked at the end.

- The compiler generates `Map<ID, Employee>` only when it sees both the full template definition and the concrete types. That is why everything is in `Map.h`; with the definitions in a `Map.cpp` the linker would report `undefined reference`.
- If several `.cpp` files use the same `Map<K, V>`, each `.o` gets its own copy of the functions, and the linker keeps one. This is allowed for templates.
- `operator<<` for `Employee` and `Book` is not a template, so it is defined in a `.cpp`. Defined in the header without `inline` it would cause `multiple definition` as soon as two `.cpp` files included it.

## Build & run (WSL / Linux)

```
make test       # unit tests
make valgrind   # tests under valgrind, fails on leaks/errors
```
