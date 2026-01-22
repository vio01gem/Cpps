#ifndef CONTACT_HPP
#define CONTACT_HPP

#include <iostream>
#include <string>

class Contact {
private:
    std::string _firstName;
    std::string _lastName;
    std::string _nickname;
    std::string _PhoneNumber;
    std::string _DarkestSecret;

public:
    void setFirstName(const std::string& s);
    std::string getFirstName() const;
};

#endif
