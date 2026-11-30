# matrix

`Matrix` class of `double` values with **reference counting**: copies share one block of data and the data is copied
only when a shared matrix is modified (copy-on-write).

- Copy constructor and copy assignment only increase the counter, the destructor frees the data when the last owner is gone.
- Elements are stored as on the lecture's *Two-Dimensional Arrays* slides: an array of row pointers into one contiguous block, allocated with `new` / `delete`.
- Compound assignment operators (`+=`, `-=`, `*=`), binary `+`, `-`, `*`, `==` / `!=`, `operator<<` and `operator>>`.
- `Matrix::fromFile(path)` reads a matrix from a file in the format `rows cols v11 v12 ...`.
- No standard library containers, only `std::string`.

## Reading vs writing an element

`m(r, c)` on a `const Matrix` returns `double`, so it can only read.
On a non-const matrix it returns `Matrix::Cref`, a proxy that remembers the matrix and the position:

- converting `Cref` to `double` (`double x = m(0, 0);`) only reads, shared data stays shared,
- assigning to `Cref` (`m(0, 0) = 5;`) detaches the matrix from the shared data before writing.

If `operator()` returned `double&`, every access would have to detach, even a read.

## Exceptions

One class per error type, each derived from a standard exception:

| Class | Base | Thrown when |
|---|---|---|
| `InvalidSize` | `std::invalid_argument` | rows or cols `<= 0` |
| `DimensionMismatch` | `std::invalid_argument` | `+`, `-` on different sizes, `*` with `left.cols != right.rows` |
| `IndexOutOfRange` | `std::out_of_range` | `m(r, c)` outside the matrix |
| `FileError` | `std::runtime_error` | file cannot be opened |
| `FormatError` | `std::runtime_error` | stream does not contain a valid matrix |

## Build & run (WSL / Linux)

```
make test       # unit tests
make valgrind   # tests under valgrind, fails on leaks/errors
```

## Expected results checked in Wolfram Alpha

`A = {{1,2},{3,4}}`, `B = {{5,6},{7,8}}`

| Test | Query | Expected |
|---|---|---|
| `testAddSubtract` / `testCompoundAssignDetaches` | [`A + B`](https://www.wolframalpha.com/input?i=%7B%7B1%2C2%7D%2C%7B3%2C4%7D%7D%20%2B%20%7B%7B5%2C6%7D%2C%7B7%2C8%7D%7D) | `{{6,8},{10,12}}` |
| `testAddSubtract` | [`A - B`](https://www.wolframalpha.com/input?i=%7B%7B1%2C2%7D%2C%7B3%2C4%7D%7D%20-%20%7B%7B5%2C6%7D%2C%7B7%2C8%7D%7D) | `{{-4,-4},{-4,-4}}` |
| `testMultiplication` | [`{{1,2,3},{4,5,6}} . {{7,8},{9,10},{11,12}}`](https://www.wolframalpha.com/input?i=%7B%7B1%2C2%2C3%7D%2C%7B4%2C5%2C6%7D%7D%20.%20%7B%7B7%2C8%7D%2C%7B9%2C10%7D%2C%7B11%2C12%7D%7D) | `{{58,64},{139,154}}` |
