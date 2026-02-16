#include "HumanA.hpp"
#include <iostream>

// Constructor - simply initializes the _name and _weapon (private members variables) with the name and weapon passed as arguments
HumanA::HumanA(const std::string &name, Weapon &weapon) : _name(name), _weapon(weapon) {}

// Attack - simply prints out the attack message using the human's name and their weapon type
void HumanA::attack() const {
    std::cout << _name << " attacks with their " << _weapon.getType() << std::endl;
}
