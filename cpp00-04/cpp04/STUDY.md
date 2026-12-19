# CPP04 — Study Guide

## Big idea
Subtype polymorphism: you hold a `Dog` or `Cat` through an `Animal *` and the right
`makeSound()` runs at runtime because it is `virtual`. ex00 shows what breaks without
`virtual` (WrongAnimal). ex01 adds a heap-allocated `Brain` -> deep copy + virtual destructor
matter. ex02 makes the base abstract (`AAnimal`) so it can't be instantiated.

## ex00 — Polymorphism
**Subject asks:** `Animal` with protected `type`, `getType()`, `makeSound()`; `Dog`/`Cat`
override the sound. Also `WrongAnimal`/`WrongCat` *without* virtual to show the difference.

**Key code** (`Animal.hpp` vs `WrongAnimal.hpp`):
```cpp
virtual ~Animal();                    |   ~WrongAnimal();
virtual void makeSound() const;       |   void makeSound() const;
```
**Trace** (`main`):
1. `const Animal *dog = new Dog();` -> "[Animal] Default constructor" then "[Dog] Default constructor"
2. `dog->makeSound()` -> vtable lookup -> "[Dog] Woof! Woof!"
3. `delete dog` -> "[Dog] Destructor" then "[Animal] Destructor" (virtual dtor)
4. `wrongCat->makeSound()` -> "[WrongAnimal] Generic wrong animal sound..." (static binding)
5. `delete wrongCat` -> only "[WrongAnimal] Destructor called" (WrongCat dtor skipped)
6. array of 4 Animals (Dog, Cat, Dog, Cat): type + sound, then deleted in a loop

**Why it's done this way:**
- `type` is `protected` so Dog/Cat set it in their ctor body (`type = "Dog";`).
- `getType()` is not virtual: it just reads the shared `type` member, no need.
- The Wrong* pair exists only to prove that `virtual` is what makes dispatch dynamic.

**Evaluator questions:**
- What does `virtual` do? -> call resolved at runtime via the object's vtable.
- Why must `~Animal()` be virtual? -> `delete` through `Animal*` must run `~Dog()` first.
- Why does WrongCat print the WrongAnimal sound? -> pointer type decides when not virtual.
- Why does `wrongCat->getType()` still say "WrongCat"? -> the member `type` was set by WrongCat's ctor.

**Try this:** remove `virtual` from `Animal::makeSound` -> Dog/Cat in `main` say
"[Animal] Generic animal sound...".

**Watch out:**
- `delete wrongCat` through `WrongAnimal*` with a non-virtual dtor is technically undefined
  behaviour. It is the point of the demo, but say "UB" if asked, not "just skips WrongCat".

## ex01 — I don't want to set the world on fire
**Subject asks:** `Brain` with `std::string ideas[100]`. Dog/Cat own a `Brain*` (new in ctor,
delete in dtor). Array of half Dogs/half Cats deleted as `Animal*`. Copies must be deep.

**Key code** (`Dog.cpp`):
```cpp
Dog::Dog(const Dog &other) : Animal(other), brain(new Brain(*other.brain)) { ... }

Dog &Dog::operator=(const Dog &other) {
    if (this != &other) {
        Animal::operator=(other);
        *brain = *other.brain;          // copy the ideas into OUR existing Brain
    }
```
**Deep vs shallow:**
```
shallow (default copy):  a.brain ---> [Brain] <--- b.brain   -> double delete!
deep (this code):        a.brain ---> [Brain #1]
                         b.brain ---> [Brain #2]  (ideas copied one by one)
```
**Trace:**
1. 3 Dogs + 3 Cats: "[Animal] Default" -> "[Brain] Default" -> "[Dog] Default"
2. `delete animals[i]` -> "[Brain] Destructor" -> "[Dog] Destructor" -> "[Animal] Destructor"
   (Brain prints first because `delete brain;` runs before the Dog message)
3. `Dog copiedDog(baseDog)` then change copy idea 0:
   "After change -> base: Protect the house | copy: Play in the park"
4. `assignedCat = baseCat` (operator=) -> same proof for Cat
5. subject test `new Dog` / `new Cat` deleted as `const Animal*`; valgrind: 0 leaks

**Why it's done this way:**
- `operator=` reuses the existing Brain (`*brain = *other.brain`) -> no leak, no realloc.
- `Brain` copy ctor/`operator=` loop over all 100 ideas.
- `getIdea` returns a static empty string for bad index instead of reading out of bounds.

**Evaluator questions:**
- What if you used the default copy ctor? -> two Dogs share one Brain -> double free.
- How do you prove the copy is deep? -> change copy's idea, base unchanged (main does this).
- Why the self-assignment check? -> `a = a` must not break anything.
- Who deletes the Brain? -> `~Dog()` / `~Cat()`, reached through the virtual `~Animal()`.

**Try this:** replace `brain(new Brain(*other.brain))` with `brain(other.brain)` -> output
shows both changed, and the program crashes with "double free" at exit.

**Watch out:**
- `WrongAnimal.*` / `WrongCat.*` are in the folder and included by `main.cpp`, but not in the
  Makefile `SRCS` and never used. Harmless, but an evaluator may ask why they're there.
- Makefile has no `%.o` rule (relies on make's implicit rule, which still uses `CXX`/`CXXFLAGS`).

## ex02 — Abstract class
**Subject asks:** make the base non-instantiable. This code renames it to `AAnimal`.

**Key code** (`AAnimal.hpp`):
```cpp
virtual ~AAnimal();
std::string getType() const;
virtual void makeSound() const = 0;   // pure virtual -> abstract class
```
**Trace:** `const AAnimal *dog = new Dog();` -> "[AAnimal] Default" -> "[Brain] Default" ->
"[Dog] Default"; `dog->makeSound()` -> "[Dog] Woof! Woof!"; `delete dog` -> Brain, Dog,
AAnimal destructors. Same for Cat ("[Cat] Meow~").

**Why it's done this way:**
- `= 0` means "no generic sound exists"; any class with a pure virtual can't be instantiated.
- Pointers/references to `AAnimal` are still allowed -> polymorphism unchanged.
- Dog/Cat must implement `makeSound`, otherwise they'd be abstract too.

**Evaluator questions:**
- Can you write `new AAnimal()`? -> No, compile error: abstract type.
- Can an abstract class have a constructor? -> Yes, it runs when building a Dog/Cat.
- Abstract vs interface? -> interface = only pure virtuals (no data); AAnimal has `type`.

**Try this:** add `AAnimal a;` in main -> "cannot declare variable 'a' to be of abstract type".

**Watch out:**
- `Dog()`/`Cat()` no longer use the init list here: `brain = new Brain();` is in the body
  (fine, but differs from ex01).
- The commented-out "should not work" test uses `Animal`, not `AAnimal`; fix it mentally
  before showing it.
- `main` doesn't test deep copy in ex02 (only in ex01); be ready to add it live.
- Wrong* files again present but not built.

## Defense cheat sheet
- `virtual` = runtime dispatch through the vtable; without it, the pointer type decides.
- Base class used polymorphically needs a `virtual` destructor.
- Ctor order: Animal -> (Brain) -> Dog. Dtor order: Dog body (deletes Brain) -> Animal.
- `type` is `protected`; derived ctors set it in the body.
- WrongAnimal: non-virtual `makeSound` and dtor -> WrongCat says the WrongAnimal sound.
- Brain: `std::string ideas[100]`, owned via `Brain *brain` in Dog/Cat.
- Deep copy ctor: `new Brain(*other.brain)`.
- Deep `operator=`: `*brain = *other.brain` (reuses existing Brain, no leak).
- Shallow copy = shared pointer = double delete.
- `getIdea` bad index -> returns a static empty string.
- Pure virtual `= 0` -> class is abstract -> cannot be instantiated.
- Abstract classes still have ctors/dtors and can hold data.
- valgrind on ex00/ex01/ex02: 0 errors, no leaks.
- Makefiles: `c++ -Wall -Wextra -Werror -std=c++98`; binaries `Animal`, `Animal`, `AAnimal`.
