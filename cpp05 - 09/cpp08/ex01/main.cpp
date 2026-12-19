#include "Span.hpp"
#include <iostream>
#include <vector>

int main()
{
    Span sp(5);

    sp.addNumber(6);
    sp.addNumber(3);
    sp.addNumber(17);
    sp.addNumber(9);
    sp.addNumber(11);

    std::cout << "Shortest: " << sp.shortestSpan() << std::endl;
    std::cout << "Longest: " << sp.longestSpan() << std::endl;

    // 6th number in a Span of 5 -> SpanFullException
    try
    {
        sp.addNumber(42);
    }
    catch (std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    Span range(5);
    std::vector<int> numbers;

    numbers.push_back(10);
    numbers.push_back(20);
    numbers.push_back(30);

    // Range version: adds 3 numbers in one call using iterators.
    range.addNumber(numbers.begin(), numbers.end());

    std::cout << "Range shortest: " << range.shortestSpan() << std::endl;
    std::cout << "Range longest: " << range.longestSpan() << std::endl;

    return 0;
}
