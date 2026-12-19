#include "RPN.hpp"

// Usage: ./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
// The whole expression is ONE argument (inside quotes).
int main(int ac, char **av)
{
    if (ac != 2)
    {
        std::cerr << "Usage: ./RPN 'expression'" << std::endl;
        std::cerr << "expression example: \"3 5 + 2 * 8 /\"" << std::endl;
        return 1;
    }
    // Any error (bad token, not enough numbers, division by 0) throws -> one message, exit 1.
    try
    {
        RPN rpn;
        rpn.evaluate(av[1]);
        if (rpn.getResultSize() == 0)       // ./RPN "" -> nothing to calculate
        {
            std::cerr << "Error: empty expression." << std::endl;
            return 1;
        }
        if (rpn.getResultSize() != 1)
        {
            std::cerr << "Error: The user input has too many values." << std::endl;
            return 1;
        }
        std::cout << rpn.getResult() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}
