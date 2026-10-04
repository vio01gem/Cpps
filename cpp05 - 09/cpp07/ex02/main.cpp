#include "Array.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

// Small helper to print a whole Array of any type.
template <typename T>
void	printArray(const std::string& name, const Array<T>& array)
{
    std::cout << name << " (size " << array.size() << "): ";
    for (unsigned int i = 0; i < array.size(); i++)
        std::cout << "[" << array[i] << "] ";   // array is const -> uses the CONST operator[]
    std::cout << std::endl;
}

int main()
{
    std::cout << "========== Subject Tip: new int() ==========\n";
    {
        int*    a = new int();   // the () -> value is 0, not garbage

        std::cout << "*a = " << *a << std::endl;
        delete a;
    }


    std::cout << "\n========== Empty Array ==========\n";
    try
    {
        Array<int>  empty;

        std::cout << "size() = " << empty.size() << std::endl;
        std::cout << "Trying empty[0] -> should throw" << std::endl;
        std::cout << empty[0] << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Array of n Elements (default-initialized) ==========\n";
    {
        Array<int>          numbers(5);
        Array<std::string>  words(3);

        printArray("numbers", numbers);     // all 0
        printArray("words  ", words);       // all "" (empty strings)

        for (unsigned int i = 0; i < numbers.size(); i++)
            numbers[i] = (i + 1) * 10;      // non-const operator[] -> we can WRITE
        words[0] = "Hello";
        words[1] = "Violet";
        words[2] = "42";

        printArray("numbers", numbers);
        printArray("words  ", words);
    }


    std::cout << "\n========== Copy Constructor (deep copy) ==========\n";
    {
        Array<int>  original(3);

        original[0] = 1;
        original[1] = 2;
        original[2] = 3;

        Array<int>  copy(original);

        copy[0] = 100;          // change the COPY...
        original[2] = 300;      // ...and the ORIGINAL

        printArray("original", original);   // 1 2 300  -> not affected by copy
        printArray("copy    ", copy);       // 100 2 3  -> not affected by original
    }


    std::cout << "\n========== Assignment Operator (deep copy) ==========\n";
    {
        Array<int>  a(2);
        Array<int>  b(5);   // different size on purpose

        a[0] = 7;
        a[1] = 8;

        b = a;              // b throws away its 5 elements and becomes a copy of a
        b[0] = 70;

        printArray("a", a);    // 7 8
        printArray("b", b);    // 70 8  (size 2 now)

        Array<int>& sameB = b;  // another name for b (writing "b = b" directly makes the compiler warn)

        b = sameB;              // self-assignment -> the "this != &copy" check must protect us
        printArray("b after b = b", b);
    }


    std::cout << "\n========== Out of Bounds ==========\n";
    {
        Array<int>  numbers(3);

        try
        {
            std::cout << "numbers[2]  = " << numbers[2] << " (last valid index)" << std::endl;
            std::cout << "numbers[3]  -> should throw" << std::endl;
            numbers[3] = 42;
        }
        catch (std::exception& e)
        {
            std::cerr << "Exception caught: " << e.what() << std::endl;
        }

        try
        {
            std::cout << "numbers[-1] -> should throw (-1 becomes a huge unsigned int)" << std::endl;
            numbers[-1] = 42;
        }
        catch (std::exception& e)
        {
            std::cerr << "Exception caught: " << e.what() << std::endl;
        }
    }


    std::cout << "\n========== const Array (read-only) ==========\n";
    try
    {
        const Array<int>    frozen(2);

        std::cout << "frozen[0] = " << frozen[0] << std::endl;
        // frozen[0] = 5;   <- would NOT compile: the const operator[] returns const T&
        std::cout << "frozen[9] -> should throw" << std::endl;
        std::cout << frozen[9] << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Big Random Test: Array vs Normal Array ==========\n";
    {
        const unsigned int  MAX = 750;
        Array<int>          numbers(MAX);
        int*                mirror = new int[MAX];  // a normal C++ array with the same values

        std::srand(std::time(NULL));
        for (unsigned int i = 0; i < MAX; i++)
        {
            const int value = std::rand();

            numbers[i] = value;
            mirror[i] = value;
        }

        Array<int>  copy(numbers);
        Array<int>  assigned;

        assigned = numbers;

        bool    same = true;

        for (unsigned int i = 0; i < MAX; i++)
        {
            if (numbers[i] != mirror[i] || copy[i] != mirror[i] || assigned[i] != mirror[i])
                same = false;
        }
        std::cout << (same ? "OK: all 750 values match in numbers, copy and assigned"
                           : "KO: some values are different!") << std::endl;
        delete[] mirror;
    }

    return 0;
}
