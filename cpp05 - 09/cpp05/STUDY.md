# CPP05 — Study Guide

## Big idea
Exceptions. A function that hits an error does not return a code. It `throw`s an object,
and the stack unwinds until a matching `catch` handles it. Every exception class here
inherits `std::exception` and overrides `what()`. Grade 1 is the best and 150 is the worst,
so "good enough" always means `grade <= required`.

```
try { Bureaucrat b("X", 0); }  --> ctor: grade < 1 --> throw GradeTooHighException()
         |                                                  |
         |   (stack unwinds, b is never fully built)        v
catch (std::exception& e) <---------------------------------+   e.what() -> "Grade is too high!"
```

## ex00 — Mommy, when I grow up, I want to be a bureaucrat!
**Subject asks:** A `Bureaucrat` with a const name and a grade from 1 to 150. It throws when the grade goes out of range and has an `operator<<`.
**Key code:** (Bureaucrat.cpp)
```cpp
void Bureaucrat::incrementGrade()
{
    if (_grade <= 1)
        throw GradeTooHighException();
    _grade--;            // increment = better = smaller number
}
```
**Trace:** (main.cpp)
1. `Bureaucrat bob("Bob", 50)` prints `Bob, bureaucrat grade 50.`
2. `("High", 0)`: the ctor throws, and catch prints `Grade is too high!` on cerr.
3. `("Low", 151)` prints `Grade is too low!`.
4. `Boss` at grade 1 calls `incrementGrade()`, which throws. The second print is skipped.
5. `Intern` at grade 150 calls `decrementGrade()`, which throws `Grade is too low!`.

**Why it's done this way:**
- The exceptions are nested classes (`Bureaucrat::GradeTooHighException`), as the subject asks.
- `what() const throw()` uses the C++98 exception spec and has to match `std::exception::what`.
- The program catches `std::exception&` by reference, so the virtual `what()` resolves to your override and the object is not copied or sliced.
- `operator=` copies only `_grade`, because `_name` is `const` and cannot be reassigned.

**Evaluator questions:**
- Q: Why catch by reference? A: To keep polymorphism, so `what()` calls the derived version, and to avoid a copy.
- Q: What happens to an object whose ctor throws? A: It never exists, and its destructor does not run.
- Q: Why does the default ctor use 150? A: Every object must be valid, and 150 is always in range.
- Q: Why `throw()` after `what()`? A: It promises that `what()` itself will not throw (C++98 style).

**Try this:** In `main`, replace `catch (std::exception& e)` with `catch (Bureaucrat::GradeTooLowException& e)` in the "Too High" block. That exception goes uncaught and the program calls `terminate()` (abort).

## ex01 — Form up, maggots!
**Subject asks:** Add a `Form` with a const name, a bool `_isSigned`, and const sign/exec grades. `Form::beSigned()` throws if the bureaucrat's grade is too low. `Bureaucrat::signForm()` prints the result.
**Key code:** (Form.cpp + Bureaucrat.cpp)
```cpp
void Form::beSigned(const Bureaucrat& bureaucrat) {
    if (bureaucrat.getGrade() <= _signGrade) _isSigned = true;
    else throw GradeTooLowException();
}
// Bureaucrat::signForm: try { form.beSigned(*this); ... " signed " }
//                       catch (std::exception& e) { ... " couldn't sign " ... e.what() }
```
**Trace:**
```
bob(50).signForm(important[20])
   -> important.beSigned(bob): 50 <= 20? no -> throw Form::GradeTooLowException
   <- caught INSIDE signForm -> "Bob couldn't sign Important Form because Form grade too low!"
boss(10).signForm(important)   -> 10 <= 20 -> "Boss signed Important Form", signed: 1
```
**Why it's done this way:**
- `class Form;` / `class Bureaucrat;` forward declarations break the circular include.
- `signForm` catches the exception itself, so `main`'s outer catch never sees a signing failure.
- `operator=` copies only `_isSigned`, since name and grades are `const`. After `second = first`, `Second Form` keeps its own name and grades but is now signed.

**Evaluator questions:**
- Q: Why is `beSigned` not const? A: It changes `_isSigned`.
- Q: Why can `signForm` be const? A: It changes the form, not the bureaucrat.
- Q: Where is the form's grade range validated? A: In the `Form` ctor: `<1` throws TooHigh and `>150` throws TooLow.

**Try this:** Construct `Form f("X", 20, 0)`. Expected output: `Exception caught: Form grade too high!`.
**Watch out:** `operator<<` prints `signed: 0/1` because `std::boolalpha` is not used. This is fine, but be ready to explain it.

## ex02 — No, you need form 28B, not 28C...
**Subject asks:** Make the form abstract (`AForm`) and add 3 concrete forms. `execute()` checks the signature and the exec grade, then does the form's action.
**Key code:** (AForm.cpp)
```cpp
void AForm::execute(const Bureaucrat& executor) const {
    if (!_isSigned)                        throw FormNotSignedException();
    if (executor.getGrade() > _execGrade)  throw GradeTooLowException();
    executeAction();                       // pure virtual -> child's version
}
```
**Hierarchy:**
```
                  AForm  (abstract: virtual void executeAction() const = 0; virtual ~AForm)
        ________________|_________________________
       |                         |                 |
ShrubberyCreationForm   RobotomyRequestForm   PresidentialPardonForm
  sign 145 / exec 137     sign 72 / exec 45      sign 25 / exec 5
  writes <target>_shrubbery  BZZZ + rand()%2   "<target> has been pardoned by Zaphod Beeblebrox."
```
**Trace:** `boss(40).executeForm(robot)` calls `robot.execute(boss)`. The form is signed and 40 <= 45, so `RobotomyRequestForm::executeAction()` runs. It seeds once through `static bool seeded` and prints the drill noise, then success or failure. Back in `executeForm` you get `Boss executed RobotomyRequestForm`.
**Why it's done this way:**
- The checks are written once in the base class (template-method pattern). Children only implement `executeAction()`, which is `protected`, so it can't be called without the checks.
- `virtual ~AForm()` means `delete forms[i]` through an `AForm*` also runs the child's destructor. Valgrind shows 0 leaks.
- Child ctors take only `target`. Name and grades are hard-coded in the `AForm(...)` init list.
- Shrubbery uses `fileName.c_str()`, because C++98 `ofstream` takes a `const char*`.

**Evaluator questions:**
- Q: Why can't you write `AForm f;`? A: It has a pure virtual function, so the class is abstract.
- Q: Why `AForm::operator=(copy)` inside the child's `operator=`? A: So the base part (`_isSigned`) is copied too.
- Q: Where is `srand` called? A: In `RobotomyRequestForm::executeAction`, only once, guarded by a `static bool`.

**Try this:** Remove `virtual` from `~AForm()` and run `make`. It now fails: `-Wall -Werror` reports `delete` called on an abstract class with a non-virtual destructor. Without the flags, the children's `_target` strings would never be destroyed.
**Watch out:**
- In Shrubbery, if the file can't be opened, `executeAction` prints `Error: could not create ...` and `return`s without throwing. `executeForm` then still prints `Boss executed ShrubberyCreationForm`. This was verified in a read-only folder. Expect an evaluator to ask about it.
- Running `./Bureaucrat` creates `garden_shrubbery` and `office_shrubbery` in the current dir. Delete them before you push, and maybe add `rm -f *_shrubbery` to the defense steps.

## ex03 — At least this beats coffee-making
**Subject asks:** An `Intern` with `makeForm(name, target)` that returns a new `AForm*`, or reports an error. No if/else-if chain.
**Key code:** (Intern.cpp)
```cpp
AForm* (*creators[3])(const std::string&) = {
    &createShrubbery, &createRobotomy, &createPardon };
for (int i = 0; i < 3; i++)
    if (formName == names[i]) {
        std::cout << "Intern creates " << formName << std::endl;
        return creators[i](target);
    }
```
**Trace:**
1. `makeForm("robotomy request", "Bender")` matches `names[1]` and calls `createRobotomy`, which does `new RobotomyRequestForm("Bender")`.
2. `main` prints `*rrf` and then `delete rrf`.
3. `makeForm("coffee request", ...)` matches nothing. It prints to cerr and returns `NULL`. `delete NULL` is a safe no-op.
4. `LowGuy(150)` + pardon prints `couldn't sign` and then `couldn't execute ... AForm is not signed!`.

**Why it's done this way:**
- Parallel arrays (name to function pointer) replace the forbidden if/else forest.
- The creator functions are file-`static`, so they're private to Intern.cpp.
- The caller owns the returned pointer and must `delete` it. Valgrind on ex03 shows 0 bytes in use at exit.

**Evaluator questions:**
- Q: Read `AForm* (*creators[3])(const std::string&)` out loud. A: An array of 3 pointers to functions that take `const std::string&` and return `AForm*`.
- Q: Who frees the form? A: The caller (`main`), with `delete`.
- Q: Why does Intern's copy ctor do `(void)copy`? A: Intern has no members, and `(void)` silences `-Wunused`.

**Try this:** Add a 4th name/creator pair, for example a second alias `"pardon"` mapped to `createPardon`, and raise the arrays and the loop bound to 4. `makeForm("pardon", "X")` then works.
**Watch out:** Same Shrubbery file issue as ex02. The run creates `Target_shrubbery`.

## Defense cheat sheet
- Grade 1 is the best and 150 the worst. Check with `grade <= required`.
- Increment means `_grade--`, and decrement means `_grade++`.
- Exceptions are nested classes, inherit `std::exception`, and override `const char* what() const throw()`.
- Always catch by reference: `catch (std::exception& e)`.
- A throwing ctor means the object never existed, and its dtor is not called.
- `signForm`/`executeForm` catch internally and print `couldn't ... because <what()>`.
- `const` members (`_name`, the grades) are set only in init lists. `operator=` can't change them.
- Forward declarations (`class AForm;`) avoid circular includes.
- `AForm` is abstract through `executeAction() const = 0`, which is `protected`.
- `execute()` checks first that the form is signed and then the exec grade, then calls the virtual action.
- A virtual destructor is required to `delete` through a base pointer.
- The grades are 145/137 (shrubbery), 72/45 (robotomy) and 25/5 (pardon).
- Robotomy runs `rand() % 2` (50%) and seeds once via `static bool seeded`.
- Intern uses an array of function pointers, returns `NULL` on an unknown name, and the caller `delete`s.
- All Makefiles use `c++ -Wall -Wextra -Werror -std=c++98`. Every exercise binary is named `Bureaucrat`.
