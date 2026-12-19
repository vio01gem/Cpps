# CPP02 — Study Guide

## Big idea
Orthodox Canonical Form (default ctor, copy ctor, copy assignment, destructor) and operator
overloading, built around a `Fixed` class: a number stored as an `int` (`_fixedValue`) with
the last 8 bits (`_fractionalBits = 8`) as the fraction. Real value = raw / 256.

```
raw (int)  : 0000 ... 0000 1010 | 0000 0000   -> 10 << 8 = 2560
             integer part       | 8 frac bits -> 2560 / 256 = 10.0
```

## ex00 — My First Class in Orthodox Canonical Form
**Subject asks:** `Fixed` with the 4 canonical members + `getRawBits` / `setRawBits`.
**Key code** (`Fixed.cpp`):
```cpp
Fixed::Fixed(const Fixed &other) : _fixedValue(other._fixedValue) { ... }
Fixed &Fixed::operator=(const Fixed &other) {
    std::cout << "Copy assignment operator called." << std::endl;
    if (this != &other)
        _fixedValue = other.getRawBits();
    return *this;
}
```
**Trace** (`main`):
1. `Fixed a;` -> `Default constructor called.`
2. `Fixed b(a);` -> `Copy constructor called.`
3. `Fixed c; c = b;` -> `Default constructor called.`, `Copy assignment operator called.`, `getRawBits member function called.`
4. 3x (`getRawBits member function called.` + `0`), then 3x `Destructor called.` (reverse order: c, b, a).

**Why it's done this way:**
- `if (this != &other)` guards self-assignment (`a = a`).
- `operator=` returns `Fixed&` so `a = b = c` chains.
- `static const int _fractionalBits = 8`: one value shared by all objects, integral so it can be initialized in the class.

**Evaluator questions:**
- Copy ctor vs assignment? -> ctor builds a NEW object; `=` overwrites an EXISTING one.
- Why `const Fixed&` parameter? -> no copy (passing by value would call the copy ctor recursively), and no modification.
- Why does `getRawBits` print? -> subject requires it, so you can see who calls it.

**Try this:** write `Fixed d = a;` -> `Copy constructor called.` (not assignment: `d` is being created).

**Watch out:**
- Messages end with a `.` (`Default constructor called.`); subject output has no dot.
- The copy ctor copies the member directly, so the subject's sample lines `Copy assignment operator called` + `getRawBits...` after `Copy constructor called` do NOT appear. Valid, but explain it if the evaluator diffs output.

## ex01 — Towards a more useful fixed-point number class
**Subject asks:** add int and float constructors, `toFloat`, `toInt`, and `operator<<`.
**Key code:**
```cpp
_fixedValue = num << _fractionalBits;                 // int ctor
_fixedValue = roundf(num * (1 << _fractionalBits));   // float ctor
return static_cast<float>(_fixedValue) / (1 << _fractionalBits);  // toFloat
return _fixedValue >> _fractionalBits;                // toInt
```
**Trace:** `Fixed const c(42.42f)` -> `42.42 * 256 = 10859.52` -> `roundf` -> `10860` -> `10860 / 256 = 42.4219`.
`a = Fixed(1234.4321f)` -> temp built (`Float constructor called`), assigned, temp destroyed.
Output: `a is 1234.43`, `b is 10`, `c is 42.4219`, `d is 10`, then `1234 / 10 / 42 / 10 as integer`.

**Why it's done this way:**
- `<< 8` is `* 256`; `>> 8` is `/ 256` (drops the fraction).
- `roundf` instead of truncation -> nearest representable value, smaller error.
- `operator<<` is a free function: the left operand is `std::ostream`, not `Fixed`.

**Evaluator questions:**
- Why is `c` 42.4219 not 42.42? -> precision is 1/256 = 0.00390625.
- Why return `std::ostream&` from `<<`? -> chaining `cout << a << b`.
- Fixed vs float? -> fixed has constant precision and exact integer ops; float has range.

**Try this:** `Fixed e(0.001f)` -> prints `0` (smaller than 1/256 rounds to raw 0).
**Watch out:** `num << 8` on a negative `int` is technically undefined in C++98 (works in practice).

## ex02 — Now we're talking
**Subject asks:** comparison ops, `+ - * /`, pre/post `++`/`--` (step = 1/256), static `min`/`max`.
**Key code:**
```cpp
Fixed Fixed::operator*(const Fixed &other) const {
    return Fixed(this->toFloat() * other.toFloat());
}
Fixed Fixed::operator++(int) {
    Fixed temp = *this;
    _fixedValue++;
    return temp;
}
```
**Trace** (`main`):
```
a            -> 0
++a          -> 0.00390625   (raw 0 -> 1, returns a itself)
a            -> 0.00390625
a++          -> 0.00390625   (copy taken BEFORE raw 1 -> 2)
a            -> 0.0078125
b = 5.05*2   -> 10.1016
max(a, b)    -> 10.1016
```
**Why it's done this way:**
- Comparisons compare raw ints directly: exact, no conversion.
- Arithmetic converts to float and back through the float ctor: simple and correct for normal ranges.
- Pre-inc returns `Fixed&` (same object); post-inc returns a copy of the old value (`int` dummy param marks it).
- Two `min`/`max` overloads: non-const refs for modifiable objects, const refs for `const` ones (`b` is const, so `max(a, b)` uses the const version).

**Evaluator questions:**
- Why does `++a` add 0.00390625, not 1? -> it adds 1 to the raw value = 1/256.
- Why are `min`/`max` `static`? -> they don't need `this`, called as `Fixed::max(a, b)`.
- Pre vs post cost? -> post makes a copy (see `Copy constructor called.` in the output).

**Try this:** `std::cout << Fixed(10) / Fixed(4)` -> `2.5`.

**Watch out:**
- Division by zero is not handled: `toFloat()/0` gives inf, and `roundf(inf)` stored into an `int` is undefined.
- Going through `float` loses precision for big values (float has 24 mantissa bits; raw can need 31).
- Every arithmetic op prints `Float constructor called` (from the temporary), so the output is noisy.

## Defense cheat sheet
- OCF = default ctor, copy ctor, copy assignment operator, destructor.
- Copy ctor: new object. `operator=`: existing object, check self-assignment, return `*this`.
- Destructors run in reverse order of construction.
- Raw value = real * 256; precision = 1/256 = 0.00390625.
- int -> fixed: `<< 8`; fixed -> int: `>> 8`; fixed -> float: `/ 256.0`.
- float -> fixed uses `roundf` (from `<cmath>`).
- `operator<<` is a non-member, prints `toFloat()`, returns `std::ostream&`.
- Comparison ops compare `_fixedValue` directly.
- `+ - * /` go through `toFloat()` and return a new `Fixed` by value.
- `++a` returns a reference; `a++` returns a copy of the old value.
- `operator++(int)`: the `int` is a dummy to tell post from pre.
- `min`/`max` are `static`, with const and non-const overloads.
- Floats can't be exact: 42.42 becomes 42.4219.
- All ex Makefiles produce a binary named `Fixed` with `-std=c++98`.
