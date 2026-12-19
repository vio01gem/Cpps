# CPP08 — Study Guide

## Big idea
This module is about the STL: containers (vector, deque, list, stack), iterators and
algorithms (`std::find`, `std::sort`, `std::distance`). Instead of writing loops and
managing memory yourself, you let the STL do it. Iterators are the glue: an algorithm only
sees `begin()` and `end()`, so it works with any container.

## ex00 — Easy find (`easyfind.hpp`)
**Subject asks:** template `easyfind(T&, int)` finds the first occurrence of the int in a container of ints. If nothing is found, it signals an error (your choice how).

**Key code:**
```cpp
template <typename T>
typename T::iterator easyfind(T &container, int value)
{
    typename T::iterator it;
    it = std::find(container.begin(), container.end(), value);
    if (it == container.end())
        throw NotFoundException();
    return (it);
}
```
**Trace (main):**
1. vector 0..4, search 4: prints `4 found!`.
2. deque 0..4, search 1: `1 found!`. Search 15 throws, and the catch prints `Number not found`.
3. list 0..24, search 1: found. Search 100 prints `Number not found`.

**Why it's done this way:**
- `typename T::iterator`: inside a template, the compiler can't tell if `T::iterator` is a type or a static member. `typename` tells it "type".
- `std::find` only needs forward iterators, so the same code works on vector, deque and list.
- The choice is an exception (`NotFoundException`), not returning `end()`, so the caller can't forget to check.

**Evaluator questions:**
- Why not support associative containers? -> The subject says so. Also, `map` holds pairs, so `find(int)` makes no sense there.
- What does it return? -> An iterator to the element. main dereferences it with `*`.
- Why `typename`? -> `T::iterator` is a dependent name (see above).

**Try this:** pass a `const std::vector<int>`. It fails to compile because `T::iterator` can't come from `const` begin(). A const version would need `T::const_iterator`.

## ex01 — Span (`Span.hpp/.cpp`)
**Subject asks:** a class that stores up to N ints. It has `addNumber`, `shortestSpan`, `longestSpan`, throws if full or if there are fewer than 2 numbers, and can add a whole iterator range in one call.

**Key code:**
```cpp
std::vector<int> v = numbers;
std::sort(v.begin(), v.end());
long min = static_cast<long>(v[1]) - static_cast<long>(v[0]);
for (size_t i = 1; i < v.size(); i++) {
    long diff = static_cast<long>(v[i]) - static_cast<long>(v[i - 1]);
    if (diff < min) min = diff;
}
```
**Diagram (subject numbers):**
```
added:   6  3  17  9  11
sorted:  3  6  9  11  17
gaps:      3  3  2   6      shortest = 2 (neighbours only!)
longest = back - front = 17 - 3 = 14
```
**Trace (main):**
1. `Span sp(5)` plus 5 numbers prints `Shortest: 2`, `Longest: 14`.
2. `addNumber(42)` on a full span prints `Container is full`.
3. `range.addNumber(vec.begin(), vec.end())` with {10,20,30} prints `Range shortest: 10` and `Range longest: 20`.

**Why it's done this way:**
- It sorts a **copy**, so the insertion order is kept. After sorting, the smallest gap is always between two neighbours, so the cost is O(n log n), not O(n^2).
- It casts to `long`, so `INT_MAX - INT_MIN` doesn't overflow an int.
- The range `addNumber` is a member template, so its body stays in the header. It checks `size + distance > max_size` **before** inserting, so you never get half a range.
- `std::vector` handles memory, so the default copy/assign of `numbers` is already a deep copy.

**Evaluator questions:**
- Complexity of shortestSpan? -> O(n log n) for the sort, plus one linear pass.
- Why is longest just `back() - front()`? -> In a sorted list, the extremes give the biggest gap.
- What if there's one number? -> `NotEnoughNumbersException`.

**Try this:** add 10,000 numbers with `std::vector<int> big(10000); for(i) big[i]=i*3;` and call `Span s(10000); s.addNumber(big.begin(), big.end());`. You expect shortest 3 and longest 29997.

**Watch out:**
- The subject says to test with **at least 10,000 numbers**. `main.cpp` only uses 5 and 3. Be ready to add the test above live.
- `shortestSpan`/`longestSpan` aren't `const`, so they can't be called on a `const Span&`.

## ex02 — Mutated abomination (`MutantStack.hpp/.tpp`)
**Subject asks:** make `std::stack` iterable. Keep all the stack functions and add iterators.

**Key code:**
```cpp
typedef typename std::stack<T>::container_type::iterator iterator;
...
template <typename T>
typename MutantStack<T>::iterator MutantStack<T>::begin()
{
    return (this->c.begin());
}
```
**Diagram:**
```
std::stack<T>  (adapter: push/pop/top only)
   protected:  std::deque<T> c;   <- the real storage
MutantStack<T> : public std::stack<T>
   begin()/end() -> this->c.begin()/end()      bottom ... top
   push 5,17,3  -> c = [5][17][3]   forward 5 17 3 / reverse 3 17 5
```
**Trace (main):** push 5, 17, 3. That prints `Top: 3`, then `Forward: 5 17 3`, then `Reverse: 3 17 5`.

**Why it's done this way:**
- `c` is **protected** in `std::stack`, so a derived class can reach it. No copying is needed.
- `container_type` is `std::deque<T>` by default, so its iterator types are reused.
- `this->c` is needed because the base class depends on T. Without `this->`, the name isn't looked up.
- The OCF just forwards to `std::stack`'s copy ctor and `operator=`.

**Evaluator questions:**
- Where do the iterators come from? -> The underlying deque `c`.
- Is it OK that std::stack has no virtual destructor? -> Yes, as long as you never `delete` a MutantStack through a `std::stack*`.
- Forward order? -> Bottom to top (insertion order).

**Try this:** replace `MutantStack<int>` with `std::list<int>` and use `push_back`/`back` instead of `push`/`top`. You expect the same output.

**Watch out:**
- `main.cpp` is not the subject's main. It has no `pop()`, no `size()`, no `push(737)`, no `std::stack<int> s(mstack)` copy, and no `std::list` comparison run. The subject says the output must match when you swap in `std::list`. Be ready to show that live.
- None of the Makefiles list headers as dependencies. After editing a `.hpp`/`.tpp`, run `make re`.

## Defense cheat sheet
- Containers store data. Iterators walk them. Algorithms work on iterator ranges `[begin, end)`.
- `end()` is one-past-the-last. "Not found" from `std::find` means `== end()`.
- `typename T::iterator` is required for dependent type names.
- easyfind throws `NotFoundException` ("Number not found").
- Span stores data in a `std::vector<int>`. `max_size` is fixed by the constructor.
- Errors: `SpanFullException` ("Container is full"), `NotEnoughNumbersException`.
- Shortest: sort a copy, then the min of neighbour gaps. Longest: `back - front`.
- The `long` casts avoid int overflow. The result is returned as `unsigned int`.
- Range `addNumber`: a template with `std::distance` and `insert`, checked first.
- `std::stack` is an adapter over `std::deque` by default. The deque is the protected member `c`.
- MutantStack typedefs `iterator`, `const_iterator` and the reverse ones from `container_type`.
- In templates, use `this->c` to reach members of a dependent base.
