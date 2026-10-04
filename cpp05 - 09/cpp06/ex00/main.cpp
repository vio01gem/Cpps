#include "ScalarConverter.hpp"

/*
    Usage:  ./convert <literal>

    Try these:
        ./convert 0          ./convert a          ./convert 42.0f
        ./convert nan        ./convert -inff      ./convert 2147483648
        ./convert 127        ./convert 7          ./convert hello
*/

int main(int argc, char** argv)
{
    if (argc != 2) // the program needs exactly ONE literal
    {
        std::cerr << "Usage: ./convert <literal>" << std::endl;
        std::cerr << "Example: ./convert 42.0f" << std::endl;
        return 1;
    }

    // ScalarConverter sc;   <- would NOT compile: the constructor is private.

    ScalarConverter::convert(argv[1]);
    return 0;
}
