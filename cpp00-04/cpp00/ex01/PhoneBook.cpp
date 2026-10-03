#include "PhoneBook.hpp"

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

Contact PhoneBook::getContact(int index) const
{
    return contacts[index];
}

int PhoneBook::getContactCount() const
{
    return count;
}

std::string getInput(const std::string& prompt) {
    std::string input;

    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (std::cin.eof())
            return "";
        if (!input.empty())
            return input;
        std::cout << "Error: Field Empty | Type N/A." << std::endl;
    }
}

std::string getPhoneNumberInput(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (std::cin.eof()) {
            return ""; // Return empty string on EOF to signal exit
        }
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
        return input;
    }
}

void PhoneBook::handleAdd()
{
    Contact newContact;

    std::string firstName = getInput("First Name: ");
    if(firstName.empty()){
        return;
    }
    newContact.setFirstName(firstName);

    std::string lastName = getInput("Last Name: ");
    if(lastName.empty()){
        return;
    }
    newContact.setLastName(lastName);

    std::string nickname = getInput("Nickname: ");
    if(nickname.empty()){
        return;
    }
    newContact.setNickname(nickname);  

    std::string phoneNumber = getPhoneNumberInput("Phone Number: ");
    if(phoneNumber.empty()){
        return;
    }
    newContact.setPhoneNumber(phoneNumber);

    std::string darkestSecret = getInput("Darkest Secret: ");
    if(darkestSecret.empty()){
        return;
    }
    newContact.setDarkestSecret(darkestSecret);

    addContact(newContact);
    std::cout << "Contact added successfully!" << std::endl;
}

void PhoneBook::searchContacts()
{
    if (count == 0) {
        std::cout << std::endl;
        std::cout << "|     Index|First Name| Last Name|  Nickname|" << std::endl;
        std::cout << "|----------|----------|----------|----------|" << std::endl;
        std::cout << "\nPhoneBook is empty!\n" << std::endl;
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

        std::cout << "|" << std::setw(10) << i+1 << "|" 
                  << std::setw(10) << firstName << "|" 
                  << std::setw(10) << lastName << "|" 
                  << std::setw(10) << nickname << "|" << std::endl;
    }

    int index;
    while (true) {
        std::cout << "\nEnter contact index: ";

        if (!(std::cin >> index)) {
            if (std::cin.eof())
                return;

            std::cout << "Invalid input! Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (index < 1 || index > count) {
            std::cout << "Invalid index! Try again.\n";
            continue;
        }
        break;
    }

    Contact contact = getContact(index - 1);
    std::cout << "\n~~~ Contact Details ~~~" << std::endl;
    std::cout << "First Name: " << contact.getFirstName() << std::endl;
    std::cout << "Last Name: " << contact.getLastName() << std::endl;
    std::cout << "Nickname: " << contact.getNickname() << std::endl;
    std::cout << "Phone Number: " << contact.getPhoneNumber() << std::endl;
    std::cout << "Darkest Secret: " << contact.getDarkestSecret() << std::endl;
}
