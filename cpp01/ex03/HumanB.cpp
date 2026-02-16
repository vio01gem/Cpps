#include "HumanB.hpp"
#include <iostream>

// Constructor - simply initializes the _name with the name passed as argument and _weapon is initialized to NULL (no weapon)
HumanB::HumanB(const std::string &name) : _name(name), _weapon(NULL) {}

// Set weapon
void HumanB::setWeapon(Weapon &weapon) {
    this->_weapon = &weapon;
}

// Attack
void HumanB::attack() const {
    if (_weapon) {
        std::cout << _name << " attacks with their " << _weapon->getType() << std::endl;
    } else { 
        std::cout << _name << " is unarmed" << std::endl;
    }
}
