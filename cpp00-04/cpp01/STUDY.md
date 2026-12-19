# CPP01 — Study Guide

## Big idea
Memory and indirection: stack vs heap (`new`/`delete`, `new[]`/`delete[]`), pointers vs
references, file streams, and pointers to member functions. Plus `switch` fall-through.

## ex00 — BraiiiiiiinnnzzzZ
**Subject asks:** `Zombie` class + `newZombie` (heap, returns pointer) and `randomChump` (stack, announces).
**Key code:**
```cpp
Zombie* zombie = new Zombie(name);   // newZombie.cpp
return zombie;
...
Zombie zoobie(name);                 // randomChump.cpp
zoobie.announce();
```
**Trace:** `Hombie is constructed` -> `Hombie: BraiiiiiiinnnzzzZ...` -> `delete` -> `Hombie is destructed`
-> `Stombie is constructed` -> announce -> `Stombie is destructed` (auto, end of `randomChump`).
**Why:** heap when the zombie must outlive the function; stack when it is only used inside it.
Destructor prints the name so you can prove when each object dies.
**Evaluator questions:**
- When is heap better? -> object must survive after the function returns.
- Who deletes the heap zombie? -> `main`, with `delete heapZombie;`.
**Try this:** remove `delete heapZombie;` -> no "Hombie is destructed" line (leak).

## ex01 — Moar brainz!
**Subject asks:** `zombieHorde(N, name)` allocates N zombies in ONE allocation.
**Key code** (`zombieHorde.cpp`):
```cpp
Zombie* horde = new Zombie[N];
for (int i = 0; i < N; i++){
    std::stringstream ss;
    ss << name << "-" << i + 1;
    horde[i].setName(ss.str());
}
```
**Trace:** 5x `Constructed` -> `Zordie-1..5: BraiiiiiiinnnzzzZ...` -> `delete[] horde` -> 5x `Destroyed`.
**Why:** `new[]` needs a default constructor, so names are set afterwards with `setName`.
`stringstream` builds "Zordie-1" because C++98 has no `std::to_string`.
**Evaluator questions:**
- Why `delete[]` not `delete`? -> array new must match array delete, else UB (only 1 destructor).
- Why `Zombie()` with no args? -> `new Zombie[N]` can only call the default constructor.
**Try this:** change `delete[]` to `delete` -> compiler warning / crash or missing destructors.
**Watch out:** constructor/destructor print `Constructed`/`Destroyed` without the name; and no check for `N <= 0` (`new Zombie[-1]` throws).

## ex02 — HI THIS IS BRAIN
**Subject asks:** print address and value of a string, via the variable, a pointer, and a reference.
**Key code:**
```cpp
std::string *stringPTR = &string;
std::string &stringREF = string;
```
**Trace:** the 3 addresses are identical; the 3 values are `HI THIS IS BRAIN`.
**Why:** a reference is an alias (same address); a pointer stores the address.
**Evaluator questions:**
- Pointer vs reference? -> pointer can be NULL and reseated; reference must be initialized and can't be reseated.
**Try this:** `stringREF = "X";` -> printing `string` now shows `X`.

## ex03 — Unnecessary violence
**Subject asks:** `HumanA` always armed (weapon in constructor), `HumanB` may be unarmed (`setWeapon` later).
**Key code:**
```cpp
Weapon &_weapon;   // HumanA
Weapon *_weapon;   // HumanB, set to NULL in constructor
if (_weapon) ... else std::cout << _name << " is unarmed" << std::endl;
```
**Trace:** `Bob attacks with their crude spiked club` -> `club.setType(...)` -> `Bob attacks with their some other type of club`; same for Jim.
**Why:**
- Both hold the SAME `Weapon` (by reference / by pointer), so `setType` on `club` shows up in `attack()`.
- Reference member must be bound in the init list -> fits "always has a weapon".
- Pointer can be NULL -> fits "may not have a weapon".
- `getType()` returns `const std::string&`: no copy, caller can't modify.
**Evaluator questions:**
- Why can't HumanA use a pointer / HumanB a reference? -> a reference can't be NULL or set later.
- What if `club` dies before `bob`? -> dangling reference (fine here: same scope).
**Try this:** call `jim.attack()` before `setWeapon` -> `Jim is unarmed`.

## ex04 — Sed is for losers
**Subject asks:** `./sed file s1 s2` writes `file.replace` with every `s1` replaced by `s2`; `std::string::replace` forbidden.
**Key code** (`sed.cpp`):
```cpp
while ((pos = content.find(s1, pos)) != std::string::npos) {
    content.erase(pos, s1.length());
    content.insert(pos, s2);
    pos += s2.length();
}
```
**Trace:** argc check -> reject empty `s1` or `s1 == s2` -> open input -> create `file.replace` -> `read()` whole file -> `replace()` -> write -> "File processed successfully: ...".
**Why:** `pos += s2.length()` skips the inserted text, so `s1="a" s2="aa"` doesn't loop forever.
Empty `s1` rejected: `find("")` matches everywhere -> infinite loop.
**Evaluator questions:**
- Why `.c_str()` on the filename? -> C++98 `ifstream` constructors take `const char*`.
- What if the file doesn't exist? -> "Error: Can't open file ..." and return 1.
**Try this:** `s1="ab" s2="ab"` -> refused with "Invalid replacement strings."
**Watch out:**
- `read()` appends `"\n"` after every line, so a file without a final newline gains one (`abc` -> `aXc\n`).
- `s1 == s2` is rejected as an error; the subject doesn't require that, be ready to justify it.

## ex05 — Harl 2.0
**Subject asks:** `complain(level)` calls the right private method, no if/else forest: use pointers to members.
**Key code:**
```cpp
void (Harl::*funcs[])() = { &Harl::debug, &Harl::info, &Harl::warning, &Harl::error };
std::string levels[] = {"DEBUG", "INFO", "WARNING", "ERROR"};
for (int i = 0; i < 4; i++)
    if (level == levels[i]) { (this->*funcs[i])(); return; }
```
**Trace:** `complain("INFO")` -> match at `i=1` -> `(this->*funcs[1])()` -> prints `[ INFO ]` + message.
**Why:** two parallel arrays map a string to a method; `this->*` is required to call a member pointer.
**Evaluator questions:**
- Why `this->*`? -> a member function pointer needs an object to be called on.
- Unknown level? -> loop ends, nothing printed.
**Try this:** `harl.complain("debug")` -> nothing (comparison is case-sensitive).

## ex06 — Harl filter
**Subject asks:** `./harlFilter LEVEL` prints that level and every level above it, using `switch`.
**Key code:**
```cpp
switch(index) {
    case 0: debug();
    case 1: info();
    case 2: warning();
    case 3: error(); break;
    default: std::cout << "[ Probably complaining about insignificant problems ]" << std::endl;
}
```
**Trace:** `./harlFilter WARNING` -> index 2 -> `warning()` falls through to `error()` -> `break`.
**Why:** no `break` on purpose: fall-through gives "this level and above" for free.
**Evaluator questions:**
- Why no `break` in cases 0-2? -> intentional fall-through.
- Can you `switch` on a `std::string`? -> no, only integers, so the string is mapped to `index` first.
**Try this:** `./harlFilter DEBUG` -> all 4 levels.
**Watch out:** with `g++`, `-Wextra` enables `-Wimplicit-fallthrough` and `-Werror` makes the build FAIL (`Harl.cpp:35`). It builds with clang (`c++` on this machine). If the eval machine uses g++, a `// fall through` comment before each `case` silences it.

## Defense cheat sheet
- Stack object: dies at end of scope. Heap object: lives until `delete`.
- `new` <-> `delete`, `new[]` <-> `delete[]`; never mix.
- `new Zombie[N]` calls the default constructor N times.
- No `std::to_string` in C++98 -> use `std::stringstream`.
- Reference = alias, must be initialized, never NULL, never reseated.
- Pointer = address, can be NULL, can change target.
- Reference members must be set in the constructor init list.
- HumanA: `Weapon&` (always armed); HumanB: `Weapon*` (maybe unarmed).
- `const std::string& getType() const` -> no copy, read-only.
- ex04 uses `find` + `erase` + `insert`, never `std::string::replace`.
- `ifstream(name.c_str())`: C++98 streams want `const char*`.
- Member function pointer type: `void (Harl::*)()`; call with `(this->*p)()`.
- `switch` only on integral types; fall-through = no `break`.
- Destructor messages are your proof of object lifetime during eval.
