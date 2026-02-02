#include "PhoneBook.hpp"

//Constructor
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
