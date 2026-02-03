#include "PhoneBook.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>

// Constructor
PhoneBook::PhoneBook()
{
    count = 0;
    _nextIndex = 0;
}

void PhoneBook::addContact(Contact contact)
{
    contacts[_nextIndex] = contact;
    if (count < 8)
        count++;
    _nextIndex = ((_nextIndex + 1) % 8);
}

Contact PhoneBook::getContact(int index)
{
    return contacts[index];
}

int PhoneBook::getContactCount() const
{
    return count;
}

void PhoneBook::handleAdd()
{
    Contact newContact;
    std::string input;

    while (true) {
        std::cout << "First Name: ";
        std::getline(std::cin, input);
        if (!input.empty())
            break;
        std::cout << "Error: Field Empty | Type N/A." << std::endl;
    }
    newContact.setFirstName(input);

    while (true) {
        std::cout << "Last Name: ";
        std::getline(std::cin, input);
        if (!input.empty())
            break;
        std::cout << "Error: Field Empty | Type N/A." << std::endl;
    }
    newContact.setLastName(input);

    while (true) {
        std::cout << "Nickname: ";
        std::getline(std::cin, input);
        if (!input.empty())
            break;
        std::cout << "Error: Field Empty | Type N/A." << std::endl;
    }
    newContact.setNickname(input);

    while (true) {
        std::cout << "Phone Number: ";
        std::getline(std::cin, input);
        if (input.empty()) {
            std::cout << "Error: Field Empty | Type N/A." << std::endl;
            continue;
        }
        if (input.length() > 10) {
            std::cout << "Error: Max 10 digits." << std::endl;
            continue;
        }
        bool allDigits = true;
        for (size_t i = 0; i < input.length(); i++) {
            if (!std::isdigit(input[i])) {
                allDigits = false;
                break;
            }
        }
        if (!allDigits) {
            std::cout << "Error: Digits only." << std::endl;
            continue;
        }
        break;
    }
    newContact.setPhoneNumber(input);

    while (true) {
        std::cout << "Darkest Secret: ";
        std::getline(std::cin, input);
        if (!input.empty())
            break;
        std::cout << "Error: Field Empty | Type N/A." << std::endl;
    }
    newContact.setDarkestSecret(input);

    addContact(newContact);
    std::cout << "Contact added successfully!" << std::endl;
}

void PhoneBook::searchContacts()
{
    if (count == 0) {
        std::cout << "PhoneBook is empty!" << std::endl;
        return;
    }

    std::cout << std::endl;
    std::cout << "|     Index|First Name| Last Name|  Nickname|" << std::endl;
    std::cout << "|----------|----------|----------|----------|" << std::endl;

    for (int i = 0; i < count; i++) {
        std::string firstName = getContact(i).getFirstName();
        std::string lastName = getContact(i).getLastName();
        std::string nickname = getContact(i).getNickname();

        // Check if longer than 10 chars and add dot
        if (firstName.length() > 10)
            firstName = firstName.substr(0, 9) + ".";
        if (lastName.length() > 10)
            lastName = lastName.substr(0, 9) + ".";
        if (nickname.length() > 10)
            nickname = nickname.substr(0, 9) + ".";

        std::cout << "|" << std::setw(10) << i << "|" 
                  << std::setw(10) << firstName << "|" 
                  << std::setw(10) << lastName << "|" 
                  << std::setw(10) << nickname << "|" << std::endl;
    }

    int index;
    while (true) {
        std::cout << std::endl << "Enter contact index: ";
        if (!(std::cin >> index)) {
            std::cout << "Invalid input! Enter a number." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n'); //WHY: this function ignores up to 10000 characters or 
        // until newline because if the user inputs invalid data (like letters), those characters
        // remain in the input buffer. If we don't clear them, the next input attempt will fail 
        // immediately because the invalid characters are still there.
            continue;
        }
        std::cin.ignore(10000, '\n');
        if (index < 0 || index >= count) {
            std::cout << "Invalid index! Try again." << std::endl;
            continue;
        }
        break;
    }

    Contact contact = getContact(index);
    std::cout << "\n~~~ Contact Details ~~~" << std::endl;
    std::cout << "First Name: " << contact.getFirstName() << std::endl;
    std::cout << "Last Name: " << contact.getLastName() << std::endl;
    std::cout << "Nickname: " << contact.getNickname() << std::endl;
    std::cout << "Phone Number: " << contact.getPhoneNumber() << std::endl;
    std::cout << "Darkest Secret: " << contact.getDarkestSecret() << std::endl;
}


//WHEN ASKS FOR INDEX AND CTRL +D IS PRESSED, THE PROGRAM KEEPS LOOPING INSTEAD OF EXITING
//cHECK IF THE LIST IF PROPERLY STORING INDEX AND REPLACING OLDEST ONES WHEN MORE THAN 8 CONTACTS ARE ADDED
//CHANGE INDEX COUNT FROM 1-8 INSTEAD OF 0-7 FOR USER FRIENDLINESS
//HANDLEADD FUNCTION: IF USER ENTERS ONLY SPACES, IT ACCEPTS IT AS A VALID INPUT. JUST MAKE SURE
