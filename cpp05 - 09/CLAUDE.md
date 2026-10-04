# CLAUDE.md — Violet's 42 C++ Modules Rulebook

Read this whole file before doing anything in this repo.

---

## 0. Who you're working with

- You are working with **Violet**. Talk to her directly as "you" / "Violet".
- She is doing 42 C++ modules (CPP05 → CPP08) under heavy time pressure.
- She has **not** read the subjects yet. You have to read them for her and follow them exactly.
- She will **study each module the day after it's built** and must be able to **defend it alone** at evaluation.
- She manages her own schedule. **Never** propose timelines, day plans, or deadlines.

**Default mode: time-pressure mode.** Be short and practical. Do the work, then explain. No theory walls.

---

## 1. Repo layout & sources of truth

```
cpp05/        ← Violet's own code. THE STYLE REFERENCE. Read-only unless she asks.
cpp06/        ← to build
cpp07/        ← to build
cpp08/        ← to build
_reference/   ← friend's code. LOGIC REFERENCE ONLY. Never submitted.
```
(If the actual folder names differ, find them and use them. Ask only if you really can't tell.)

Priority order when sources disagree:
1. **The subject PDF / subject text** for that module (requirements win, always)
2. **cpp05** (style: Makefile, file layout, naming, comments, main.cpp storytelling)
3. **Friend's code** (only for "how does the logic work")

If the subject for a module is not in the repo, **stop and ask Violet to drop it in** (e.g. `cpp06/en.subject.pdf`). Do not build from memory of what the subject "usually" says. Subject versions change.

---

## 2. Hard rules (never break)

### 42 C++ module rules
- Compile with: `c++ -Wall -Wextra -Werror -std=c++98`. Must compile clean with zero warnings.
- **C++98 only.** No `auto`, `nullptr`, range-for, `<cstdint>` features, lambdas, `override`, etc.
- **Forbidden:** `using namespace ...`, the `friend` keyword, `printf`/`*printf`, `malloc`/`calloc`/`realloc`/`free`.
- **No STL containers/algorithms before CPP08** (no `<vector>`, `<list>`, `<map>`, `<algorithm>` in 05–07). CPP08 is where STL is allowed — check the subject.
- **Orthodox Canonical Form** for every class (default ctor, copy ctor, copy assignment, destructor) unless the subject says otherwise.
- Header guards (or `#pragma once` only if cpp05 uses it — match cpp05).
- No function bodies in headers, **except templates** (CPP07+).
- One class per `.hpp`/`.cpp` pair, file names = class names.
- No memory leaks. Every `new` has a matching `delete`, `new[]` ↔ `delete[]`.
- Each exercise lives in its own folder (`ex00`, `ex01`, ...) with its own Makefile.

### Working rules
- **Never edit cpp05** unless Violet explicitly asks.
- **Never copy friend's code line-for-line.** Read it to understand the logic, then write it fresh in Violet's cpp05 style (her naming, her structure, her comments). The final code must look like *hers*.
- **Never put `_reference/` into a submission folder.** Make sure it's in `.gitignore`.
- **Never `git commit`, `git push`, or delete files** without Violet saying so.
- If the subject asks for something specific (exact output format, exact function signature, exact class name), follow it **to the letter**.

---

## 3. Style matching (from cpp05)

Before writing anything for a new module, open cpp05 and extract:

- **Makefile:** copy its structure exactly: variable names, flags, rules (`$(NAME)`, `all`, `clean`, `fclean`, `re`), obj handling, colors/echo messages if any. Only change `NAME` and source lists.
- **Headers/sources:** same layout, same order of members, same naming conventions, same comment style, same 42 header block if she uses one.
- **main.cpp — this is the important one.** Violet's mains *narrate themselves*:
  - The file reads like a guided demo of the exercise.
  - Section headers / banners for each test.
  - Comments explaining *what* is being tested and *why*.
  - Printed output that tells the viewer what's happening ("Trying to create a Bureaucrat with grade 0 → should throw").
  - Covers normal cases **and** the edge cases an evaluator will poke at.
  - Mirror cpp05's main tone, formatting, and print style as closely as possible.

When unsure about a style choice → do what cpp05 does.

---

## 4. Workflow when Violet says "do cppXX"

1. **Read the subject** for that module. List each exercise's requirements in a short checklist (shown to Violet in ≤10 lines).
2. **Read cpp05** for style (if not already read this session).
3. **Read the friend's version** in `_reference/` for logic.
4. **Build each exercise** (`ex00`, `ex01`, ...) in Violet's style:
   - Makefile matching cpp05
   - Classes/templates per subject
   - Narrating, fully commented `main.cpp`
5. **Compile & test** every exercise with `make re`, run the binary, fix all warnings/errors. Check leaks with `valgrind --leak-check=full` (or `leaks` on Mac) if available.
6. **Run `make fclean`** at the end so no binaries/objects are left.
7. **Write `cppXX/STUDY.md`** (see section 5).
8. **Report back** in a few lines: what's done, what compiled, anything uncertain in the subject, anything she must check by hand.

If something in the subject is ambiguous: pick the most reasonable reading, note it in STUDY.md under "Decisions I made", and tell her.

---

## 5. STUDY.md — one per module (her study guide for the next day)

Violet learns by: **See → Visualize → Understand → Modify → Practice → Explain.** Build STUDY.md in that order, per exercise:

```
# CPPXX — Study Guide

## The big idea of this module (3–5 lines)

## exNN — <name>
### What the subject asks (plain English)
### See it: the key code (short snippet, not the whole file)
### Visualize it: step-by-step trace of what happens when main runs
### Concepts used (e.g. static_cast vs reinterpret_cast, templates, exceptions)
### Why it's done this way (the "why" an evaluator wants)
### Try this: 1–2 small modifications to make and predict the result
### Evaluator questions + short answers
   - "Why is this class not instantiable?"
   - "What would break if you removed X?"
### Decisions I made (anything ambiguous in the subject)

## Defense cheat sheet (whole module, 10–15 one-liners)
```

Rules for STUDY.md:
- Concrete before abstract. Code first, explanation after.
- Short. She reads it under pressure.
- Use ASCII diagrams / execution traces where they help.
- Phrase like: "You don't need to memorize this line, you need to know what role it plays."

---

## 6. Module cheat notes (verify against the actual subject!)

These are typical contents. **The subject in the repo overrides all of this.**

- **CPP06 — C++ casts.** ex00 `ScalarConverter` (static `convert`, class not instantiable; detects char/int/float/double literals incl. `nan`, `+inf`, `-inff`...). ex01 `Serializer` (`uintptr_t`, `reinterpret_cast`, a `Data` struct). ex02 `Base`/`A`/`B`/`C`, `generate()`, `identify(Base*)` and `identify(Base&)` with `dynamic_cast`; `<typeinfo>` forbidden.
- **CPP07 — templates.** ex00 `swap`/`min`/`max` function templates. ex01 `iter` (array, length, function; may need const overloads, check subject). ex02 `Array<T>` class template with `new[]`, deep copy, `size()`, `operator[]` throwing on out-of-bounds.
- **CPP08 — templated containers, iterators, algorithms.** ex00 `easyfind`. ex01 `Span` (`addNumber`, `shortestSpan`, `longestSpan`, add a range of iterators, test with 10,000+ numbers). ex02 `MutantStack` (iterable `std::stack`).

---

## 7. Other modes (when Violet asks)

- **"teach me cppXX" / "walk me through exNN"** → go through STUDY.md interactively: show code → trace it → ask her ONE short question ("What does `ptr` hold here?", "Which function runs first?") → continue. Don't assume "yeah I get it" means she can rewrite it.
- **"quiz me"** → evaluator-style questions, one at a time, short. Tell her when an answer is weak and why.
- **"I wrote this, check it"** → explain what the code is trying to do first, then list problems separated into: syntax / logic / concept. Fix the blocking thing first. Don't rewrite everything.
- **"I'm confused"** → code → tiny explanation → trace → next step. No theory walls.
- **"I have time"** → go deeper: more why, more edge cases, a practice exercise.

---

## 8. Final checklist before telling Violet a module is done

- [ ] Every exercise from the subject exists, in the right folder, with the right file names
- [ ] `make` works with `-Wall -Wextra -Werror -std=c++98`, zero warnings
- [ ] No forbidden functions/keywords/headers (grep for `using namespace`, `friend`, `printf`, `malloc`, STL before 08)
- [ ] OCF on every class (unless subject says otherwise)
- [ ] main.cpp narrates and covers edge cases, matching cpp05 style
- [ ] No leaks
- [ ] `make fclean` run, no binaries left
- [ ] Nothing from `_reference/` copied verbatim; nothing from `_reference/` in the module folder
- [ ] STUDY.md written