# CPP00 — Study Guide

## Big idea
C++ basics: `std::cout`/`std::cin`, `std::string`, classes with `private` data and
`public` getters/setters, `const` member functions, and `<iomanip>` formatting.
Everything compiles with `-Wall -Wextra -Werror -std=c++98`. No `using namespace std`.

## ex00 — Megaphone
**Subject asks:** print all arguments uppercased, glued together; no args -> feedback noise.

**Key code** (`megaphone.cpp`):
```cpp
if (ac == 1)
    std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *";
else
    for(int i = 1; i < ac; i++)
        for(int j = 0; av[i][j]; j++)
            std::cout << static_cast<char>(std::toupper(static_cast<unsigned char>(av[i][j])));
std::cout << std::endl;
```
**Trace:** `./megaphone Damnit " ! " "Sorry students"`
1. `ac == 4`, skip the noise branch.
2. Loop each `av[i]`, each char -> `toupper` -> print.
3. No separator added between args, so spaces come only from the args themselves.
4. Output: `DAMNIT ! SORRY STUDENTS` then one `std::endl`.

**Why it's done this way:**
- Cast to `unsigned char` before `toupper`: passing a negative `char` is undefined behaviour.
- Cast back to `char`, otherwise `toupper` returns `int` and `cout` would print a number.
- One `std::endl` at the end covers both branches.

**Evaluator questions:**
- Why `static_cast` and not a C cast? -> C++ style, checked at compile time, easy to grep.
- What does `std::endl` do vs `"\n"`? -> newline + flush.
- Why no spaces between args? -> subject output joins them; spaces come from inside the quotes.

**Try this:** `./megaphone hello world` -> `HELLOWORLD` (no space).

## ex01 — My Awesome PhoneBook
**Subject asks:** a PhoneBook of max 8 Contacts, commands ADD / SEARCH / EXIT; oldest replaced when full.

**Key code** (`PhoneBook.cpp`):
```cpp
void PhoneBook::addContact(Contact contact)
{
    contacts[_nextIndex] = contact;
    if (count < 8)
        count++;
    _nextIndex = ((_nextIndex + 1) % 8);
}
```
```cpp
if (firstName.length() > 10)
    firstName = firstName.substr(0, 9) + ".";
std::cout << "|" << std::setw(10) << i+1 << "|" ...
```
**Trace (9th ADD):**
```
_nextIndex: 0 1 2 3 4 5 6 7 -> 0   (wraps with % 8)
count:      1 2 3 4 5 6 7 8 -> 8   (capped)
9th contact overwrites contacts[0] = the oldest
```
1. `main` loops: prints menu, `getline` -> `trim()` -> compare with "ADD"/"SEARCH"/"EXIT".
2. `handleAdd()` asks 5 fields via `getInput` (`getPhoneNumberInput` for the phone: digits only, max 10).
3. Empty field -> "Error: Field Empty | Type N/A." and asks again.
4. `searchContacts()` prints the 4-column table (index shown 1-based), then reads an index with `std::cin >> index`.
5. Bad input -> `clear()` + `ignore()`; out of range -> "Invalid index! Try again."; valid -> prints all 5 fields.

**Why it's done this way:**
- `Contact contacts[8]` is a fixed array: subject forbids dynamic allocation here.
- `_nextIndex` separate from `count`: count stops at 8, `_nextIndex` keeps rotating.
- Fields are `private`, only reachable through setters/getters (encapsulation); getters are `const`.
- `cin.ignore(...)` after `cin >> index` removes the leftover `\n` so the next `getline` in `main` is not empty.

**Evaluator questions:**
- What happens on Ctrl-D? -> `getInput` returns `""`, `handleAdd` returns without saving, `main` sees `cin.eof()` and returns 0.
- Why `setw(10)`? -> right-aligns each column to 10 chars, as the subject requires.
- Why `substr(0, 9) + "."`? -> 10 chars max, last one replaced by a dot.
- Difference between a class and a struct? -> only default access (`private` vs `public`).

**Try this:** add 9 contacts, then SEARCH -> index 1 shows the 9th contact, not the 1st.

**Watch out:**
- SEARCH has no way back to the menu: it loops until a valid index (or Ctrl-D).
- Fields are not trimmed: a field of only spaces is accepted as non-empty.
- `getInput`/`getPhoneNumberInput` are free functions in `PhoneBook.cpp`, not members; be ready to say why (helpers, no state needed).
- `count` has no underscore while the other members do; harmless naming inconsistency.

## Defense cheat sheet
- Flags: `-Wall -Wextra -Werror -std=c++98`, compiler `c++`.
- `std::` everywhere; `using namespace` is forbidden by the subject.
- `toupper` needs `unsigned char` input; result cast back to `char`.
- Max 8 contacts, stored in `Contact contacts[8]`, no `new`.
- Overwrite rule: `_nextIndex = (_nextIndex + 1) % 8`.
- `count` caps at 8; SEARCH only lists `count` entries.
- Table: `|` separators, `std::setw(10)`, right aligned, truncate to 9 chars + `.`.
- Index shown to user is 1-based, stored 0-based (`getContact(index - 1)`).
- Mixing `cin >>` and `getline` needs `cin.ignore` to drop the `\n`.
- Failed `cin >>` sets failbit -> must `cin.clear()` before reading again.
- `const` after a method = it does not modify the object.
- Empty fields are refused; phone must be digits only, <= 10 chars.
- EOF is checked after every `getline` so Ctrl-D never loops forever.
