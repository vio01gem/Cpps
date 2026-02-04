#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"

class PhoneBook {
private:
    Contact contacts[8];
    int count;
    int _nextIndex; // tracks the next index to add next contact

public:
    PhoneBook();
    void addContact(Contact c);
    Contact getContact(int index) const;
    int getContactCount() const;
    void handleAdd();
    void searchContacts();
};

#endif
