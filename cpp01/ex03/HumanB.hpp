#ifndef HUMANB_HPP
#define HUMANB_HPP

#include <string>
#include <iostream>
#include "Weapon.hpp"

class HumanB {
private:
    std::string _name;
    Weapon *_weapon;   // HumanB may have no weapon (pointer), because a pointer may be NULL and can be assigned later to point to a Weapon object.

public:
    // Constructor takes only the name as weapon will be set later using setWeapon method
    HumanB(const std::string &name);

    // Set the weapon later 
    void setWeapon(Weapon &weapon);

    // Attack function
    void attack() const;
};

#endif
