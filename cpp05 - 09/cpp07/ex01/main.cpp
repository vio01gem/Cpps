#include "iter.hpp"

// ---------- Functions we will pass to iter ----------

// Template, const reference -> only reads.
template <typename T>
void	printElement(const T& element)
{
    std::cout << "[" << element << "] ";
}

// Template, non-const reference -> changes the element.
template <typename T>
void	doubleIt(T& element)
{
    element = element * 2;
}

// Normal function, non-const reference.
void	toUpper(std::string& word)
{
    for (size_t i = 0; i < word.length(); i++)
        word[i] = std::toupper(static_cast<unsigned char>(word[i]));
}

int main()
{
    std::cout << "========== int Array: Read, Then Modify ==========\n";
    {
        int numbers[] = {1, 2, 3, 4, 5};

        std::cout << "Before   : ";
        ::iter(numbers, 5, printElement<int>);    // instantiated function template
        std::cout << std::endl;

        ::iter(numbers, 5, doubleIt<int>);        // changes the real array

        std::cout << "Doubled  : ";
        ::iter(numbers, 5, printElement<int>);
        std::cout << std::endl;
    }


    std::cout << "\n========== std::string Array: Template + Normal Function ==========\n";
    {
        std::string words[] = {"hello", "world", "hajmoham", "42"};

        std::cout << "Before   : ";
        ::iter(words, 4, printElement<std::string>);
        std::cout << std::endl;

        ::iter(words, 4, toUpper);                // a normal function works too

        std::cout << "toUpper  : ";
        ::iter(words, 4, printElement<std::string>);
        std::cout << std::endl;
    }


    std::cout << "\n========== const Array: Read-Only ==========\n";
    {
        const double prices[] = {1.5, 2.25, 9.99};

        std::cout << "prices   : ";
        ::iter(prices, 3, printElement<double>);
        std::cout << std::endl;

        // ::iter(prices, 3, doubleIt<double>);   <- would NOT compile (const array)
    }


    std::cout << "\n========== Edge Cases ==========\n";
    {
        int numbers[] = {7, 8, 9};

        std::cout << "length 0 : ";
        ::iter(numbers, 0, printElement<int>);
        std::cout << "(nothing printed)" << std::endl;

        std::cout << "length 1 : ";
        ::iter(numbers, 1, printElement<int>);
        std::cout << std::endl;

        int* nothing = NULL;

        std::cout << "NULL     : ";
        ::iter(nothing, 3, printElement<int>);
        std::cout << "(no crash)" << std::endl;
    }

    return 0;
}
