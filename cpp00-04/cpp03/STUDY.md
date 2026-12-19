# CPP03 — Study Guide

## Big idea
Inheritance: you write `ClapTrap` once, then `ScavTrap` and `FragTrap` reuse it and only
change the stats, the `attack()` message and add one special ability. ex03 is the diamond:
`DiamondTrap` inherits from both, and `virtual` inheritance keeps a single `ClapTrap` inside it.
Key skill: knowing the construction/destruction order and who builds the base.

## ex00 — Aaaaand... OPEN!
**Subject asks:** a `ClapTrap` with name, HP 10, energy 10, damage 0, and `attack`,
`takeDamage`, `beRepaired`. Attack/repair cost 1 energy; no HP or no energy = can't act.

**Key code** (`ClapTrap.cpp`):
```cpp
void ClapTrap::attack(const std::string &target) {
    if (energyPoints == 0 || hitPoints == 0) { /* "cannot attack..." */ return; }
    std::cout << "ClapTrap " << name << " attacks " << target << ", causing "
              << attackDamage << " points of damage!" << std::endl;
    energyPoints--;
}
```
**Trace** (`main`):
1. `ClapTrap Player("Player")` -> "ClapTrap Player constructed." (10/10/0)
2. attack (E 9), `takeDamage(5)` (HP 5), `beRepaired(3)` (HP 8, E 8)
3. loop attacks 8 times -> E 0, next attack prints "cannot attack..."
4. `dead.takeDamage(10)` -> HP not > 10 -> HP = 0, "has been destroyed!"; attack refused
5. end of main: destructors run in reverse order (`dead` first, then `Player`)

**Why it's done this way:**
- Members are `private` here; `main` reads them via const getters for `printStatus`.
- `takeDamage` checks `hitPoints > amount` before subtracting: `unsigned int` would wrap below 0.
- Orthodox Canonical Form: default ctor, copy ctor, `operator=` (self-check), destructor.

**Evaluator questions:**
- Why `unsigned int`? -> HP/energy can't be negative; but you must guard subtraction (done).
- Does `takeDamage` cost energy? -> No, only `attack` and `beRepaired` do.

**Try this:** `Player.takeDamage(100)` first, then `attack` -> "cannot attack due to lack of hit points or energy."

**Watch out:**
- `beRepaired` checks only `energyPoints == 0`, not `hitPoints == 0`: a destroyed ClapTrap can
  repair back to life (subject: "can't do anything" at 0 HP). Same in ex01-ex03.

## ex01 — Serena, my love!
**Subject asks:** `ScavTrap` derives from `ClapTrap`: HP 100, energy 50, damage 20, own
`attack()` message, `guardGate()`. Show the ctor/dtor chaining.

**Key code** (`ScavTrap.cpp`):
```cpp
ScavTrap::ScavTrap(const std::string &name) : ClapTrap(name) {
    hitPoints = 100;
    energyPoints = 50;
    attackDamage = 20;
    std::cout << "ScavTrap " << name << " constructed." << std::endl;
}
```
**Trace** (construction / destruction):
```
ScavTrap guard("Guardian");
  ClapTrap Guardian constructed.   <- base first
  ScavTrap Guardian constructed.   <- then derived
... end of main ...
  ScavTrap Guardian destructed.    <- derived first
  ClapTrap Guardian destructed.    <- base last
```
Then: attack (E 49), takeDamage(30) -> 70, repair 15 -> 85 (E 48), drain 48 attacks,
repair fails (no energy), `takeDamage(200)` -> destroyed, `guardGate()` still prints.

**Why it's done this way:**
- ClapTrap members changed `private` -> `protected` so ScavTrap can set the stats.
- Base is built by `ClapTrap(name)` in the init list, then stats overwritten in the body.
- `ScavTrap::operator=` calls `ClapTrap::operator=(copy)` to copy the base part.

**Evaluator questions:**
- Why protected, not public? -> children can access, outside code still can't.
- Order of ctors/dtors? -> base then derived; destruction is reversed.
- Is `attack` overridden polymorphically? -> No, it's not `virtual`; it *hides* ClapTrap's.

**Try this:** `ClapTrap *p = &guard; p->attack("x");` -> prints the **ClapTrap** message
(static binding, no `virtual`).

**Watch out:**
- `~ClapTrap()` is not `virtual`. `ClapTrap *p = new ScavTrap("x"); delete p;` is undefined
  behaviour (ScavTrap dtor skipped). Main never does this, but be ready to explain it.
- `guardGate()` works even with 0 HP (main's own comment notes it).

## ex02 — Repetitive work
**Subject asks:** `FragTrap`, same pattern: HP 100, energy 100, damage 30, `highFivesGuys()`.

**Key code** (`FragTrap.cpp`):
```cpp
void FragTrap::highFivesGuys(void) {
    std::cout << "FragTrap " << name << " requests high fives!" << std::endl;
}
```
**Trace:** `FragTrap player("Player")` -> "ClapTrap Player constructed." then "FragTrap Player
constructed." -> attack (E 99), -40 HP, +20 HP, `highFivesGuys()`, drain energy, destroy,
dtors "FragTrap ... destructed." then "ClapTrap ... destructed.".

**Why it's done this way:**
- Exact copy of the ScavTrap pattern; ScavTrap is compiled in but `main` only uses FragTrap.

**Evaluator questions:**
- Reused from ClapTrap? -> members, `takeDamage`, `beRepaired`, getters. Redefined: ctors, dtor, `attack`.

**Try this:** add `ScavTrap s("S");` in main -> two independent ctor/dtor chains.

## ex03 — Now it's weird!
**Subject asks:** `DiamondTrap : FragTrap, ScavTrap`. Own private `name`; ClapTrap's name is
`name + "_clap_name"`. HP/damage from FragTrap, energy from ScavTrap, `attack` from ScavTrap,
`whoAmI()` prints both names.

**Key code** (`DiamondTrap.cpp`, headers use `class FragTrap : virtual public ClapTrap`):
```cpp
DiamondTrap::DiamondTrap(const std::string &name) : ClapTrap(name + "_clap_name"),
        FragTrap(name), ScavTrap(name), name(name) {
    hitPoints = 100;  energyPoints = 50;  attackDamage = 30;
}
void DiamondTrap::attack(const std::string &target) { ScavTrap::attack(target); }
```
**Diagram:**
```
          ClapTrap            (virtual base: ONE copy)
          /      \
   FragTrap      ScavTrap     (both: virtual public ClapTrap)
          \      /
        DiamondTrap           (own private std::string name)
```
**Trace** (real output):
```
ClapTrap Hybrid_clap_name constructed.   <- virtual base, built by DiamondTrap
FragTrap Hybrid constructed.             <- declaration order: FragTrap, ScavTrap
ScavTrap Hybrid constructed.
DiamondTrap Hybrid constructed.
whoAmI -> "DiamondTrap name: Hybrid | ClapTrap name: Hybrid_clap_name"
attack -> "ScavTrap Hybrid_clap_name attacks Enemy, causing 30 points of damage!"
dtors: DiamondTrap -> ScavTrap -> FragTrap -> ClapTrap
```
**Why it's done this way:**
- Without `virtual`, DiamondTrap holds two ClapTraps -> `name`/`hitPoints` are ambiguous.
- With a virtual base, the **most derived** class constructs it; the `ClapTrap(name)` calls
  inside FragTrap/ScavTrap ctors are ignored.
- Stats are hard-coded in the body because ScavTrap's body ran last (it set damage to 20).
- `getName()` is redeclared so `printStatus` shows the DiamondTrap name, not the clap name.

**Evaluator questions:**
- Why does FragTrap build before ScavTrap? -> order in `class DiamondTrap : public FragTrap,
  public ScavTrap`, not the init-list order.
- Two `name`s? -> `DiamondTrap::name` hides `ClapTrap::name`; reach the base with `ClapTrap::name`.
- Why is `ScavTrap` message shown with `Hybrid_clap_name`? -> ScavTrap::attack uses ClapTrap::name.

**Try this:** remove `virtual` from FragTrap.hpp/ScavTrap.hpp -> compile errors "ambiguous"
(e.g. on `hitPoints`), and ClapTrap would be built twice.

**Watch out:**
- Stats are magic numbers (100/50/30) instead of reading Frag/Scav values. Accepted by most,
  but be ready to say why (ScavTrap overwrites damage/HP in its body).
- `whoAmI()` is not `const` (minor).

## Defense cheat sheet
- Construction: base -> derived. Destruction: derived -> base.
- Virtual base is constructed first, by the most-derived class.
- Non-virtual bases are built in declaration order, not init-list order.
- `protected` = visible to derived classes, hidden from outside.
- Member functions here are not `virtual`: redefining `attack` = name hiding, not overriding.
- `~ClapTrap()` is not virtual: deleting a derived via `ClapTrap*` is UB.
- ClapTrap 10/10/0, ScavTrap 100/50/20, FragTrap 100/100/30, DiamondTrap 100/50/30.
- `attack` and `beRepaired` cost 1 energy; `takeDamage` costs nothing.
- `takeDamage` clamps HP at 0 to avoid unsigned underflow.
- `beRepaired` does not check HP == 0 (known gap).
- Derived `operator=` calls `ClapTrap::operator=(copy)` to copy the base part.
- `DiamondTrap::attack` forwards to `ScavTrap::attack`; `whoAmI` prints both names.
- All Makefiles: `c++ -Wall -Wextra -Werror -std=c++98`, rules all/clean/fclean/re.
