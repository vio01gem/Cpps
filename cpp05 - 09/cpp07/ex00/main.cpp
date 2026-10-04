#include "whatever.hpp"
#include <iostream>
#include <string>

/*
    Why "::swap" and not just "swap"?
    "::" = use the one from the GLOBAL scope = OUR template.
    Without it, the compiler could pick std::swap / std::min / std::max instead.
*/

int main( void )
{
    std::cout << "========== Subject Test (exact code from the subject) ==========\n";
    {
        int a = 2;
        int b = 3;

        ::swap( a, b );
        std::cout << "a = " << a << ", b = " << b << std::endl;
        std::cout << "min( a, b ) = " << ::min( a, b ) << std::endl;
        std::cout << "max( a, b ) = " << ::max( a, b ) << std::endl;

        std::string c = "chaine1";
        std::string d = "chaine2";

        ::swap(c, d);
        std::cout << "c = " << c << ", d = " << d << std::endl;
        std::cout << "min( c, d ) = " << ::min( c, d ) << std::endl;
        std::cout << "max( c, d ) = " << ::max( c, d ) << std::endl;
    }


    std::cout << "\n========== Other Types: double and char ==========\n";
    {
        double  x = 4.2;
        double  y = -1.5;

        ::swap(x, y);
        std::cout << "x = " << x << ", y = " << y << std::endl;    // x = -1.5, y = 4.2
        std::cout << "min(x, y) = " << ::min(x, y) << std::endl;   // -1.5
        std::cout << "max(x, y) = " << ::max(x, y) << std::endl;   // 4.2

        char    p = 'z';
        char    q = 'a';

        std::cout << "min('z', 'a') = " << ::min(p, q) << std::endl;  // 'a' comes first in ASCII
        std::cout << "max('z', 'a') = " << ::max(p, q) << std::endl;
    }


    std::cout << "\n========== Equal Values -> Must Return the SECOND One ==========\n";
    {
        // Both are 42, so we can't see the difference by VALUE.
        // We compare ADDRESSES: the returned reference must be "second" itself.
        int first = 42;
        int second = 42;

        std::cout << "&first  = " << &first << std::endl;
        std::cout << "&second = " << &second << std::endl;
        std::cout << "&min    = " << &::min(first, second)
                  << (&::min(first, second) == &second ? "  -> second, OK" : "  -> first, KO") << std::endl;
        std::cout << "&max    = " << &::max(first, second)
                  << (&::max(first, second) == &second ? "  -> second, OK" : "  -> first, KO") << std::endl;
    }

    return 0;
}
