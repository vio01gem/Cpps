#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"

class PhoneBook {
private:
    Contact contacts[8];
    int count;
    int _nextIndex;

public:
    PhoneBook();
    void addContact(Contact c);
    Contact getContact(int index);
    int getContactCount() const;
    void handleAdd();
};

#endif
