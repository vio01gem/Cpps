#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <exception>

/*
    The cast used in this exercise: dynamic_cast
    - generate() hands us a Base*, we don't know if it's really an A, B or C.
    - static_cast would just trust us (no check). dynamic_cast CHECKS the real type at runtime.
    - It only works on polymorphic classes (at least one virtual function)
      -> that's why Base has a virtual destructor.

    dynamic_cast asks at RUNTIME: "is this Base really an A?"

        with a POINTER   -> wrong type gives NULL          (so we use if / else)
        with a REFERENCE -> wrong type THROWS an exception (so we use try / catch)
                            (a reference can never be NULL)

    <typeinfo> is forbidden, so we catch std::exception instead of std::bad_cast.
*/

// Randomly creates an A, B or C and returns it as a Base*.
// Uses "new" -> the caller must "delete" it.
Base*   generate(void)
{
    int pick = std::rand() % 3; // rand() gives a big number, "% 3" keeps only 0, 1 or 2

    if (pick == 0)
    {
        std::cout << "generate(): created an A" << std::endl;
        return new A();
    }
    if (pick == 1)
    {
        std::cout << "generate(): created a B" << std::endl;
        return new B();
    }
    std::cout << "generate(): created a C" << std::endl;
    return new C();
}

// Pointer version: a failed dynamic_cast returns NULL.
void    identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknown" << std::endl;
}

// Reference version: a failed dynamic_cast THROWS. No pointers allowed in here.
void    identify(Base& p)
{
    try
    {
        (void)dynamic_cast<A&>(p); // (void) - we don't need the result, only to know if it throws
        std::cout << "A" << std::endl;
        return;
    }
    catch (std::exception&) {} // not an A -> try the next one

    try
    {
        (void)dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
        return;
    }
    catch (std::exception&) {}

    try
    {
        (void)dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;
        return;
    }
    catch (std::exception&) {}

    std::cout << "Unknown" << std::endl;
}

int main()
{
    std::srand(std::time(NULL)); // seed -> a different random order every run

    std::cout << "========== Random Objects: Pointer vs Reference ==========\n";
    for (int i = 1; i <= 5; i++)
    {
        std::cout << "\n--- Round " << i << " ---" << std::endl;
        Base*   obj = generate();

        std::cout << "identify(Base*) : ";
        identify(obj);
        std::cout << "identify(Base&) : ";
        identify(*obj);

        delete obj; // generate() used new
    }


    std::cout << "\n========== Known Objects (no randomness) ==========\n";
    {
        A   a;
        B   b;
        C   c;

        std::cout << "a -> pointer: "; identify(&a);
        std::cout << "a -> reference: "; identify(a);
        std::cout << "b -> pointer: "; identify(&b);
        std::cout << "b -> reference: "; identify(b);
        std::cout << "c -> pointer: "; identify(&c);
        std::cout << "c -> reference: "; identify(c);
    }


    std::cout << "\n========== Edge Case: Plain Base (not A, B or C) ==========\n";
    {
        Base    plain;

        std::cout << "pointer: "; identify(&plain);     // all 3 casts return NULL
        std::cout << "reference: "; identify(plain);    // all 3 casts throw
    }


    std::cout << "\n========== Edge Case: NULL Pointer ==========\n";
    {
        Base*   nothing = NULL;

        std::cout << "pointer: "; identify(nothing);    // dynamic_cast on NULL just gives NULL back
    }

    return 0;
}
