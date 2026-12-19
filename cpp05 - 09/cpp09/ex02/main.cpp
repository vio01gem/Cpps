#include "PmergeMe.hpp"

// Usage: ./PmergeMe 3 5 9 7 4
// Big test: ./PmergeMe `shuf -i 1-100000 -n 3000 | tr "\n" " "`
int main(int ac, char **av)
{
    // Bad input (negative, not a number, > INT_MAX) throws -> one message, exit 1.
    try
    {
        PmergeMe pmerge;
        pmerge.processInput(ac, av);
        pmerge.sortAndDisplay(ac, av);
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}
