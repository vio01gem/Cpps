#include <iostream>
#include "MutantStack.hpp"

int main()
{
    MutantStack<int> mstack;

    mstack.push(5);
    mstack.push(17);
    mstack.push(3);

    std::cout << "Top: " << mstack.top() << std::endl;

    // Normal std::stack cannot do this: no begin()/end(). MutantStack adds them.
    // Forward = bottom -> top (5 17 3), reverse = top -> bottom.
    std::cout << "Forward: ";
    for (MutantStack<int>::iterator it = mstack.begin();
         it != mstack.end(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;

    std::cout << "Reverse: ";
    for (MutantStack<int>::reverse_iterator it = mstack.rbegin();
         it != mstack.rend(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;

    return 0;
}