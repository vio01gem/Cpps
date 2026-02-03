#include <iostream>
#include <string>
#include "PhoneBook.hpp"

int main()
{
    PhoneBook phonebook;
    std::string cmd;

    while (true)
    {
        std::cout << " ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
        std::cout << "|     Enter a command: ADD / SEARCH / EXIT    |" << std::endl;
        std::cout << " ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
        std::cout << "   Type Your Command >> ";
        if (!std::getline(std::cin, cmd)) 
        {  // Check for EOF (Ctrl+D)
            std::cout << "\nBYE BYE..." << std::endl;
            break;
        }
        if (cmd == "ADD")
            phonebook.handleAdd();
        else if (cmd == "SEARCH")
            phonebook.searchContacts();
        else if (cmd == "EXIT")
        {
            std::cout << "BYE BYE..." << std::endl;
            break;
        }
        else
            std::cout << "Please enter a valid command." << std::endl;
    }
    return 0;
}
