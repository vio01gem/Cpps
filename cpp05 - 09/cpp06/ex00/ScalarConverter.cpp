#include "ScalarConverter.hpp"
#include <cstdlib>  // std::strtod - string -> double
#include <cmath>    // std::floor, std::fabs
#include <limits>   // std::numeric_limits - min/max of each type, infinity
#include <iomanip>  // std::setprecision, std::fixed
#include <cctype>   // std::isdigit, std::isprint

/*
    The cast used in this exercise: static_cast
    - It converts one VALUE type into another (char -> int, double -> float...).
    - It is checked by the compiler, and it's the "normal" cast for numbers.

    Every helper below is "static" = only visible inside THIS file.
    That way the class keeps only ONE static method (convert), like the subject asks.
*/

// All the "shapes" a literal can have.
enum e_type
{
    CHAR,
    INT,
    FLOAT,
    DOUBLE,
    INVALID
};


// ======================= Orthodox Canonical Form =======================
// All private. They exist only so nobody can create or copy the class.

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& copy)
{
    (void)copy; // (void) - tells the compiler "I know I don't use it" -> no -Wextra warning
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& copy)
{
    (void)copy;
    return *this;
}

ScalarConverter::~ScalarConverter() {}


// ======================= Detection =======================
/*
    Here we only LOOK at the string, we don't convert anything yet.

        "a"  or "'a'"           -> CHAR
        "42"  "-42"             -> INT
        "4.2f"  "nanf" "-inff"  -> FLOAT
        "4.2"   "nan"  "+inf"   -> DOUBLE
        anything else           -> INVALID
*/

// One character that is NOT a digit ("5" is the int 5, not the char '5').
// Also accepts the quoted form 'a'.
static bool isChar(const std::string& literal)
{
    if (literal.length() == 1 && !std::isdigit(static_cast<unsigned char>(literal[0])))
        return true;
    if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'')
        return true;
    return false;
}

// Optional sign, then ONLY digits. (Too big for an int is handled later, in convert().)
static bool isInt(const std::string& literal)
{
    size_t  i = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;
    if (i == literal.length()) // just "+" or "-" alone, no digits
        return false;
    for (; i < literal.length(); i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(literal[i])))
            return false;
    }
    return true;
}

// Optional sign, digits, exactly ONE dot, and at least one digit.
// "4.2" ok    "4." ok    ".5" ok    "." no    "4.2.1" no
static bool isDouble(const std::string& literal)
{
    size_t  i = 0;
    int     dots = 0;
    int     digits = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;
    for (; i < literal.length(); i++)
    {
        if (std::isdigit(static_cast<unsigned char>(literal[i])))
            digits++;
        else if (literal[i] == '.')
            dots++;
        else
            return false;
    }
    return (dots == 1 && digits > 0);
}

// A float is a double with an 'f' at the very end: "4.2f" -> check "4.2".
static bool isFloat(const std::string& literal)
{
    if (literal.length() < 2 || literal[literal.length() - 1] != 'f')
        return false;
    return isDouble(literal.substr(0, literal.length() - 1));
}

// The order matters:
// - pseudo-literals first ("inf" would otherwise look like a word -> INVALID)
// - float before double, because "4.2f" must not be seen as invalid double
static e_type detectType(const std::string& literal)
{
    if (literal.empty())
        return INVALID;
    if (literal == "nanf" || literal == "+inff" || literal == "-inff" || literal == "inff")
        return FLOAT;
    if (literal == "nan" || literal == "+inf" || literal == "-inf" || literal == "inf")
        return DOUBLE;
    if (isChar(literal))
        return CHAR;
    if (isInt(literal))
        return INT;
    if (isFloat(literal))
        return FLOAT;
    if (isDouble(literal))
        return DOUBLE;
    return INVALID;
}


// ======================= Printing =======================

// nan is the ONLY value that is not equal to itself. (std::isnan is C++11, so we can't use it.)
static bool isNan(double value)
{
    return (value != value);
}

static bool isInf(double value)
{
    return (value == std::numeric_limits<double>::infinity()
        || value == -std::numeric_limits<double>::infinity());
}

// Whole number (42)   -> fixed with 1 decimal: "42.0"   (subject output shows 42.0f / 42.0)
// Decimal (4.2)       -> normal print with enough digits (float ~7, double ~15)
static void printNumber(double value, int precision)
{
    if (value == std::floor(value) && std::fabs(value) < 1e16)
        std::cout << std::fixed << std::setprecision(1) << value;
    else
        std::cout << std::setprecision(precision) << value;
    std::cout.unsetf(std::ios::fixed); // reset, so the next print starts clean
}

// char: only 0..127 exists in ASCII -> outside that = impossible.
//       Only 32..126 can be shown on screen -> the rest = Non displayable.
static void printChar(double value)
{
    std::cout << "char: ";
    if (isNan(value) || isInf(value) || value < 0 || value > 127)
        std::cout << "impossible" << std::endl;
    else if (!std::isprint(static_cast<int>(value)))
        std::cout << "Non displayable" << std::endl;
    else
        std::cout << "'" << static_cast<char>(value) << "'" << std::endl;
}

// int: nan/inf have no int version, and the value must fit between INT_MIN and INT_MAX.
static void printInt(double value)
{
    std::cout << "int: ";
    if (isNan(value) || isInf(value)
        || value < static_cast<double>(std::numeric_limits<int>::min())
        || value > static_cast<double>(std::numeric_limits<int>::max()))
        std::cout << "impossible" << std::endl;
    else
        std::cout << static_cast<int>(value) << std::endl;
}

// float: nan -> "nanf", inf -> "+inff" / "-inff", else the number + "f"
static void printFloat(float value)
{
    std::cout << "float: ";
    if (isNan(value))
        std::cout << "nan";
    else if (isInf(value))
        std::cout << (value > 0 ? "+inf" : "-inf");
    else
        printNumber(value, 7);
    std::cout << "f" << std::endl;
}

// double: nan -> "nan", inf -> "+inf" / "-inf", else the number
static void printDouble(double value)
{
    std::cout << "double: ";
    if (isNan(value))
        std::cout << "nan";
    else if (isInf(value))
        std::cout << (value > 0 ? "+inf" : "-inf");
    else
        printNumber(value, 15);
    std::cout << std::endl;
}

static void printImpossible()
{
    std::cout << "char: impossible" << std::endl;
    std::cout << "int: impossible" << std::endl;
    std::cout << "float: impossible" << std::endl;
    std::cout << "double: impossible" << std::endl;
}


// ======================= convert() =======================
/*
    Subject: "detect the type, convert it from string to its ACTUAL type,
              then convert it EXPLICITLY to the three other data types."

    Step 1: detectType()
    Step 2: string -> the real type    (char c / int n / float f / double d)
    Step 3: static_cast to the others  + print

    printChar / printInt take a double because every char, int and float
    fits exactly inside a double -> the range checks are written only once.
*/
void ScalarConverter::convert(const std::string& literal)
{
    e_type  type = detectType(literal);

    if (type == CHAR)
    {
        char    c = (literal.length() == 3) ? literal[1] : literal[0]; // 'a' -> take the middle, a -> take it

        printChar(static_cast<double>(c));
        printInt(static_cast<double>(c));
        printFloat(static_cast<float>(c));
        printDouble(static_cast<double>(c));
    }
    else if (type == INT)
    {
        double  check = std::strtod(literal.c_str(), NULL); // read as double first, to see if it fits in an int

        if (check < std::numeric_limits<int>::min() || check > std::numeric_limits<int>::max())
        {
            // Looks like an int, but too big for one (int overflow) -> treat it as a double.
            printChar(check);
            printInt(check);   // -> "impossible"
            printFloat(static_cast<float>(check));
            printDouble(check);
            return;
        }
        int     n = static_cast<int>(check);

        printChar(static_cast<double>(n));
        printInt(static_cast<double>(n));
        printFloat(static_cast<float>(n));
        printDouble(static_cast<double>(n));
    }
    else if (type == FLOAT)
    {
        double  check = std::strtod(literal.c_str(), NULL); // strtod also reads "nanf"/"inff" and stops at the 'f'

        if (!isInf(check) && std::fabs(check) > std::numeric_limits<float>::max())
        {
            printImpossible(); // written as a float, but too big for a float (overflow)
            return;
        }
        float   f = static_cast<float>(check);

        printChar(static_cast<double>(f));
        printInt(static_cast<double>(f));
        printFloat(f);
        printDouble(static_cast<double>(f));
    }
    else if (type == DOUBLE)
    {
        double  d = std::strtod(literal.c_str(), NULL);

        printChar(d);
        printInt(d);
        if (!isNan(d) && !isInf(d) && std::fabs(d) > std::numeric_limits<float>::max())
            std::cout << "float: impossible" << std::endl; // fits in a double, too big for a float
        else
            printFloat(static_cast<float>(d));
        printDouble(d);
    }
    else
        printImpossible(); // not a literal we know ("hello", "4.2.1", "")
}
