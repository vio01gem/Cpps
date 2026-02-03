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
    void addContact(Contact c); // store contact 
    Contact getContact(int index); // retrieve contact at index
    int getContactCount() const; // how many contacts stored
    void handleAdd(); // handle adding a new contact
    void searchContacts(); // search and display contacts
};

#endif
