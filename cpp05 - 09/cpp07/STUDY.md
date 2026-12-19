# CPP07 — Study Guide

## Big idea
A template is a recipe for code, not real code yet. The compiler writes one real
version per type you use (`swap<int>`, `swap<std::string>`, ...). This is called
**instantiation**. It happens at compile time, so the full body has to be in the header
(or in a `.tpp` that the header includes).

```
template <typename T> void swap(T&, T&)
        |  ::swap(a, b)   with int a, b      -> compiler writes swap<int>
        |  ::swap(c, d)   with std::string   -> compiler writes swap<std::string>
```

## ex00 — Start with a few functions (`whatever.hpp`)
**Subject asks:** write template `swap`, `min` and `max`. When the two values are equal, `min` and `max` return the **second** one.

**Key code:**
```cpp
template <typename T>
const T&	min(const T& a, const T& b)
{
    if (a < b)
        return a;
    return b;      // equal -> b
}
```
**Trace (main):**
1. `::swap(a, b)` with 2,3 prints `a = 3, b = 2`. Then `min = 2`, `max = 3`.
2. The strings get swapped and print `c = chaine2, d = chaine1`. Then `min = chaine1`.
3. It also runs on double and char (`min('z','a') = a`).
4. Equal values (42, 42): the code compares **addresses**. `&::min(first, second) == &second` prints `-> second, OK`.

**Why it's done this way:**
- The return type is `const T&`, so the function returns the real variable and not a copy. That is why the address test works.
- `::swap` means "use the global one". Without `::`, a `std::string` argument could make the compiler pick `std::swap` (ADL).
- `max` uses `a > b`, so equal values fall through to `return b`.

**Evaluator questions:**
- Why is everything in the .hpp? -> The compiler needs the body to instantiate it for each type.
- What does T need to support? -> `swap`: copy and `=`. `min`: `<`. `max`: `>`.
- `::min(1, 2.5)`? -> It does not compile. T can't be both int and double.

**Try this:** change the body of `min` to `if (a <= b)`. The equal test then prints `-> first, KO`.

## ex01 — Iter (`iter.hpp`)
**Subject asks:** `iter(address, length, function)` calls the function on every element. It must work with const and non-const arrays.

**Key code:**
```cpp
template <typename T, typename F>
void	iter(T* array, const size_t length, F function)
{
    if (array == NULL)
        return;
    for (size_t i = 0; i < length; i++)
        function(array[i]);
}
```
**Trace (main):**
1. `iter(numbers, 5, printElement<int>)` prints `[1] [2] [3] [4] [5]`.
2. `iter(numbers, 5, doubleIt<int>)` changes the real array, which then prints `[2] ... [10]`.
3. `toUpper` is a plain function. It turns the strings into `[HELLO] [WORLD] ...`.
4. `const double prices[]` makes T = `const double`. Only `printElement<double>` (which takes `const T&`) compiles.
5. Length 0 prints nothing. A `NULL` pointer returns early with no crash.

**Why it's done this way:**
- `F` is a second template parameter. So any function pointer (or functor) works, whatever its exact signature.
- Const support comes free from deduction. With a const array, `T*` becomes `const double*`. The commented-out `doubleIt<double>` line would fail to compile.
- You must write `printElement<int>` explicitly. A bare template name is not a function, so F can't be deduced from it.

**Evaluator questions:**
- Why `printElement<int>` and not `printElement`? -> You have to name an instantiation to get a function address.
- How do you handle const arrays without a second overload? -> T is deduced as `const X`.
- Is the NULL check required? -> No, but it's safe.

**Try this:** uncomment `::iter(prices, 3, doubleIt<double>);`. Compilation fails because you can't bind `double&` to a `const double`.

## ex02 — Array (`Array.hpp` + `Array.tpp`)
**Subject asks:** a class template `Array<T>`. It has an empty ctor, `Array(n)` with default-initialized elements, deep copy, `operator[]` that throws when out of range, and `size()`.

**Key code:**
```cpp
if (this != &copy) {
    T*  fresh = NULL;
    if (copy._size > 0) {
        fresh = new T[copy._size]();
        for (unsigned int i = 0; i < copy._size; i++)
            fresh[i] = copy._elements[i];
    }
    delete[] _elements;  _elements = fresh;  _size = copy._size;
}
```
**Deep copy diagram:**
```
original._elements -> [1][2][300]       copy(original) allocates NEW memory
copy._elements     -> [100][2][3]       -> changing one never touches the other
shallow (WRONG):   both -> same block   -> two delete[] on one block = crash
```
**Trace (main):**
1. `new int()` gives `*a = 0` (the subject tip).
2. `Array<int> empty; empty[0]` throws `Index is out of bounds!`.
3. `Array<int>(5)` gives `[0]x5`. `Array<std::string>(3)` gives `[]x3`. Both come from `new T[n]()`.
4. Copy ctor and `b = a` are independent afterwards. `b` shrinks from size 5 to size 2. The `b = sameB` self-assignment is safe.
5. `numbers[3]` and `numbers[-1]` both throw. `-1` turns into a huge `unsigned int`.
6. 750 random values: `numbers`, `copy` and `assigned` all match a plain `int[]` and print `OK`.

**Why it's done this way:**
- The empty ctor allocates nothing (`_elements = NULL`). `delete[] NULL` is safe.
- `operator=` builds `fresh` **before** it deletes the old memory. If `new` throws, the object stays intact.
- There are two `operator[]`: a non-const one (read/write) and a const one (read-only, used by `printArray`).
- The `.tpp` is included at the bottom of the .hpp, so the bodies stay visible to the compiler.

**Evaluator questions:**
- Why `new T[n]()` with `()`? -> Value-init: ints are 0, not garbage.
- Why is `index` unsigned? -> Negatives wrap to huge numbers, so one `>= _size` check covers both cases.
- What breaks if the copy ctor only copies the pointer? -> Shared memory, then a double `delete[]`.

**Try this:** remove `if (this != &copy)`. `b = sameB` still works here because `fresh` is built before the delete. Say that in the defense, but keep the guard.

**Watch out:**
- None of the 3 Makefiles list the `.hpp`/`.tpp` as dependencies. If the evaluator edits a header and runs `make`, it says "Nothing to be done". Use `make re` after any header edit.

## Defense cheat sheet
- Templates are instantiated at compile time, once per type used.
- Template bodies must be visible, so they live in the header or a `.tpp` included by it.
- `::swap` forces the global template and avoids `std::swap` through ADL.
- `min`/`max` return `const T&`. On a tie they return the 2nd argument (proved by addresses).
- `iter` takes `T*`, `size_t` and `F`. A const array deduces `T = const X`.
- You pass a template function as `printElement<int>`, with explicit instantiation.
- `Array()` does no allocation. `Array(n)` uses `new T[n]()` (zero/default init).
- Copy ctor and `operator=` both deep copy. `operator=` checks self-assignment.
- `operator[]` throws `OutOfBoundsException` (`"Index is out of bounds!"`) when `index >= _size`.
- There is a const `operator[]` so `const Array<T>&` can be read.
- `new[]` goes with `delete[]`, never plain `delete`.
- Flags: `-Wall -Wextra -Werror -std=c++98`. After touching a header, run `make re`.
