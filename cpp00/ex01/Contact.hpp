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
    //setting functions -> sets values
    void setFirstName(const std::string& s);
    void setLastName(const std::string& s);
    void setNickname(const std::string& s);
    void setPhoneNumber(const std::string& s);
    void setDarkestSecret(const std::string& s);

    //getting functions -> Reads values
    //CHECKitten which wayis correct
    //const std::string& getFirstName() const;
    //or
    //std::string getFirstName() const;
    const std::string getFirstName() const;
    const std::string getLastName() const;
    const std::string getNickname() const;
    const std::string getPhoneNumber() const;
    const std::string getDarkestSecret() const;
};

#endif
