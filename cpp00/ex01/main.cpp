#include <iostream>
#include <string>
#include "PhoneBook.hpp"

int main()
{
    PhoneBook pb;
    std::string cmd;

    while (true)
    {
        std::cout << "Enter command: ";
        std::getline(std::cin, cmd);

        if (cmd == "EXIT")
            break;
        else if (cmd == "ADD")
            pb.handleAdd();
    }
    return 0;
}
