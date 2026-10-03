#include <iostream>
#include <string>
#include "PhoneBook.hpp"

std::string trim(const std::string& str)
{
    size_t first = str.find_first_not_of(" \t");
    if (first == std::string::npos)
        return "";
    size_t last = str.find_last_not_of(" \t");
    return str.substr(first, (last - first + 1));
}

int main()
{
    PhoneBook phonebook;
    std::string cmd;

    while (true)
    {
        if(std::cin.eof()) 
            return 0;
        std::cout << " ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
        std::cout << "|     Enter a command: ADD / SEARCH / EXIT    |" << std::endl;
        std::cout << " ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
        std::cout << "   Type Your Command >> ";
        std::getline(std::cin, cmd);
        cmd = trim(cmd);
        if (std::cin.eof()) 
            return 0;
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
