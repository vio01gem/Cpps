#include "whatever.hpp"

// "::swap" = use OUR global template, not std::swap / std::min / std::max.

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
        std::cout << "x = " << x << ", y = " << y << std::endl;
        std::cout << "min(x, y) = " << ::min(x, y) << std::endl;
        std::cout << "max(x, y) = " << ::max(x, y) << std::endl;

        char    p = 'z';
        char    q = 'a';

        std::cout << "min('z', 'a') = " << ::min(p, q) << std::endl;
        std::cout << "max('z', 'a') = " << ::max(p, q) << std::endl;
    }


    std::cout << "\n========== Equal Values -> Must Return the SECOND One ==========\n";
    {
        // Same value, so we compare ADDRESSES to see which one is returned.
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
