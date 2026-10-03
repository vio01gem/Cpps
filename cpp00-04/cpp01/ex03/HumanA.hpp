#ifndef HUMANA_HPP
#define HUMANA_HPP

#include <string>
#include <iostream>
#include "Weapon.hpp"

class HumanA {
private:
    std::string _name;
    Weapon &_weapon;  // HumanA always has a weapon (reference); why? because it must be initialized when the HumanA object is created.
                    // and a refrence is given so that a NULL value can be avoided. 
public:
    // Constructor - HumanA must be initialized with a name and a weapon (reference)
    HumanA(const std::string &name, Weapon &weapon);

    // Attack function
    void attack() const;
};

#endif
