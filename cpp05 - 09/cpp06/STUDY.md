# CPP06 — Study Guide

## Big idea
C++ casts. Each exercise uses one named cast on purpose: ex00 uses `static_cast`,
ex01 uses `reinterpret_cast` and ex02 uses `dynamic_cast`. ex00 and ex01 are also
non-instantiable "toolbox" classes: every ctor is private and the class only has static methods.

```
cast              checked when   use it for                         in this module
static_cast       compile time   related value types (double->int)  ex00 ScalarConverter
reinterpret_cast  never          same bits, new type (ptr<->int)    ex01 Serializer
dynamic_cast      RUN time       downcast polymorphic Base* -> A*   ex02 identify()
const_cast        compile time   add/remove const                   not used
C-style (int)x    -              tries all of the above, silently   avoid
```

## ex00 — Conversion of scalar types
**Subject asks:** `ScalarConverter::convert(literal)` detects whether the literal is a char, int, float or double, converts it to that real type, then casts it explicitly to the other three and prints all four.
**Key code:** (ScalarConverter.cpp)
```cpp
static e_type detectType(const std::string& literal) {
    if (literal.empty()) return INVALID;
    if (literal == "nanf" || literal == "+inff" || ...) return FLOAT;
    if (literal == "nan"  || literal == "+inf"  || ...) return DOUBLE;
    if (isChar(literal)) return CHAR;   // 1 non-digit, or 'x'
    if (isInt(literal))  return INT;
    if (isFloat(literal)) return FLOAT; // isDouble + trailing 'f'
    if (isDouble(literal)) return DOUBLE;
```
**Trace:** `./convert 42.0f`
1. `detectType` checks `isFloat` and gets FLOAT.
2. `strtod("42.0f")` returns 42.0. It fits in float max, so `float f = static_cast<float>(check)`.
3. `printChar(42.0)` gives `'*'`. `printInt` gives `42`.
4. `printFloat` sees a whole number, so `printNumber` uses fixed precision 1 and prints `42.0f`. `printDouble` prints `42.0`.

Real outputs: `nan` gives `impossible / impossible / nanf / nan`. `2147483648` gives int `impossible` and float `2147483648.0f`. `0` and `127` give `Non displayable`. `hello` gives four `impossible` lines.

**Why it's done this way:**
- Only one static method sits in the class. All helpers are file-`static` functions in the .cpp.
- `printChar`/`printInt` take a `double`, because every char, int and float fits exactly in a double. The range checks are written once.
- `isNan(v)` is `v != v`, since `std::isnan` is C++11.
- An int literal is read with `strtod` first, so an overflow (for example `2147483648`) is caught and handled like a double.

**Evaluator questions:**
- Q: Why can't you write `ScalarConverter sc;`? A: The ctor is private, and `main.cpp` has a comment showing it.
- Q: Why must the pseudo-literals be checked first? A: Otherwise `inf` or `nan` would fall through to INVALID.
- Q: Why is `"5"` an int and not a char? A: `isChar` rejects a single digit.
- Q: When is a char `impossible` and when is it `Non displayable`? A: `<0 || >127` or nan/inf gives `impossible`. `!isprint` (for example 0-31 and 127) gives `Non displayable`.

**Try this:** `./convert 42.9`. The char is `'*'` and the int is `42`, because `static_cast<int>` truncates and does not round.
**Watch out:**
- Scientific notation is rejected. `1e10` and `3.5e38` print `impossible` for all four, because `isDouble` only allows digits and one `.`.
- A float literal that overflows float (for example `9999...9.0f` with 42 digits) prints `impossible` for double too, even though a double could hold it.
- A lone `+` or `-` is detected as CHAR: `./convert -` prints `'-'` and int `45`.

## ex01 — Serialization
**Subject asks:** `Serializer::serialize(Data*) -> uintptr_t` and `deserialize(uintptr_t) -> Data*`. Show that the round trip gives back the same pointer.
**Key code:** (Serializer.cpp)
```cpp
uintptr_t Serializer::serialize(Data* ptr)    { return reinterpret_cast<uintptr_t>(ptr); }
Data*     Serializer::deserialize(uintptr_t raw) { return reinterpret_cast<Data*>(raw); }
```
**Trace:**
```
Data student {42, "hajmoham", 125.5}   original = &student  -> 0x7ffc...8ee8
serialize(original)   -> raw = 140721368305384  (printed hex = same digits)
deserialize(raw)      -> back = 0x7ffc...8ee8
back == original      -> "OK: deserialize(serialize(ptr)) == ptr"
back->name = "Changed through back" -> student.name changed (same object, no copy)
```
**Why it's done this way:**
- `static_cast` refuses to convert a pointer to an integer. `reinterpret_cast` keeps the bits and changes only the type.
- `uintptr_t` is an unsigned integer that is guaranteed to hold a pointer. It comes from `<stdint.h>` in C++98.
- `Data` is a non-empty `struct` (`id`, `name`, `score`), as the subject requires.
- `Serializer` is non-instantiable like ex00, with private ctor, copy, `=` and dtor.

**Evaluator questions:**
- Q: Is the data copied? A: No. Only the address travels, which the last block of `main` proves.
- Q: Why not `unsigned int`? A: On 64-bit, a pointer is 8 bytes and `unsigned int` is 4, so the address would be truncated.
- Q: Is `reinterpret_cast` safe? A: Only for the round trip back to the original type. Nothing is checked.

**Try this:** Change `deserialize` to return `reinterpret_cast<Data*>(raw + 1)`. The comparison prints `KO`, and dereferencing it is undefined behaviour.

## ex02 — Identify real type
**Subject asks:** A `Base` with only a virtual destructor, and empty `A`, `B` and `C` classes. Write `generate()` (random `new`), `identify(Base*)` and `identify(Base&)`. `<typeinfo>` is forbidden.
**Key code:** (main.cpp)
```cpp
void identify(Base* p) {
    if (dynamic_cast<A*>(p))      std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p)) std::cout << "B" << std::endl;
    ...
void identify(Base& p) {
    try { (void)dynamic_cast<A&>(p); std::cout << "A" << std::endl; return; }
    catch (std::exception&) {}      // bad_cast, caught via its base class
```
**Trace:**
```
generate(): rand()%3 == 1 -> new B()  (returned as Base*)
identify(Base*): A* -> NULL | B* -> ok -> "B"
identify(Base&): A& -> throws bad_cast -> caught | B& -> ok -> "B"
delete obj  (virtual ~Base -> clean)
plain Base  -> "Unknown" both ways;  NULL ptr -> dynamic_cast gives NULL -> "Unknown"
```
**Why it's done this way:**
- `dynamic_cast` needs a polymorphic type, meaning at least one virtual function. The virtual `~Base()` provides it.
- A pointer cast fails by returning `NULL`. A reference cast cannot be NULL, so it throws `std::bad_cast`.
- `<typeinfo>` is forbidden, so the code catches `std::exception&`, the base class of `bad_cast`.
- `srand(time(NULL))` is called once in `main`, so each run shows a different order.

**Evaluator questions:**
- Q: What happens with `static_cast<A*>(p)` instead? A: It compiles, does not check anything, and always "succeeds". The result is wrong.
- Q: Why is there no pointer inside `identify(Base&)`? A: The subject forbids it, so the code casts directly to references.
- Q: What happens if `~Base` is not virtual? A: `dynamic_cast` does not compile, because Base is no longer polymorphic.

**Try this:** Remove `virtual` from `Base.hpp`. The compile error points at `dynamic_cast`, because the source type is not polymorphic.
**Watch out:** `Base plain;` in `main` creates a bare Base. That's fine, since the subject doesn't forbid it, but be ready to explain why it prints `Unknown`.

## Defense cheat sheet
- ex00 uses `static_cast`, ex01 `reinterpret_cast`, ex02 `dynamic_cast`. `const_cast` is not used.
- Non-instantiable class: all four canonical members are `private`, and the only public members are `static` functions.
- Helpers in ex00 are file-`static` functions, so the class has exactly one method, `convert`.
- Detection order: empty, pseudo-float, pseudo-double, char, int, float, double, invalid.
- `nan != nan` is the C++98 NaN test. Infinity comes from `std::numeric_limits<double>::infinity()`.
- Whole numbers print with `std::fixed << setprecision(1)`, which gives `42.0f` / `42.0`.
- char: out of 0..127 or nan/inf gives `impossible`. Not `isprint` gives `Non displayable`.
- int overflow is detected by reading the literal with `strtod` into a double first.
- `uintptr_t` (from `<stdint.h>`) is the integer type that is sized to hold a pointer.
- serialize/deserialize copy nothing. Only the address moves.
- `dynamic_cast` on a pointer returns NULL on failure. On a reference it throws `std::bad_cast`.
- `dynamic_cast` requires a polymorphic base, which here is the virtual destructor.
- `generate()` uses `new`, and `main` `delete`s every object. Valgrind reports 0 bytes in use.
- Binary names are `convert`, `serializer` and `identify`. All use `-Wall -Wextra -Werror -std=c++98`.
