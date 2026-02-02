#include "PhoneBook.hpp"
#include <iostream>

PhoneBook::PhoneBook()
{
    _count = 0;
    _nextIndex = 0;
}

void PhoneBook::addContact(Contact c)
{
    contacts[_nextIndex] = c;
    if (_count < 8)
        _count++;
    _nextIndex = ((_nextIndex + 1) % 8);
}

Contact PhoneBook::getContact(int index)
{
    return contacts[index];
}

int PhoneBook::getContactCount() const
{
    return _count;
}

void PhoneBook::handleAdd()
{
    Contact newContact;
    std::string input;

    std::cout << "First Name: ";
    std::getline(std::cin, input);
    if (input.empty()) {
        std::cout << "Error: Field cannot be empty!" << std::endl;
        return;
    }
    newContact.setFirstName(input);

    std::cout << "Last Name: ";
    std::getline(std::cin, input);
    if (input.empty()) {
        std::cout << "Error: Field cannot be empty!" << std::endl;
        return;
    }
    newContact.setLastName(input);

    std::cout << "Nickname: ";
    std::getline(std::cin, input);
    if (input.empty()) {
        std::cout << "Error: Field cannot be empty!" << std::endl;
        return;
    }
    newContact.setNickname(input);

    std::cout << "Phone Number: ";
    std::getline(std::cin, input);
    if (input.empty()) {
        std::cout << "Error: Field cannot be empty!" << std::endl;
        return;
    }
    newContact.setPhoneNumber(input);

    std::cout << "Darkest Secret: ";
    std::getline(std::cin, input);
    if (input.empty()) {
        std::cout << "Error: Field cannot be empty!" << std::endl;
        return;
    }
    newContact.setDarkestSecret(input);

    addContact(newContact);
    std::cout << "Contact added successfully!" << std::endl;
}
