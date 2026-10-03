#include "Weapon.hpp"

// Constructor
Weapon::Weapon(const std::string &type) : _type(type) {} // A type of weapon is initialized when the Weapon object is created

// Getter
const std::string &Weapon::getType() const {
    return _type; // Return a constant reference to the weapon type
}

// Setter
void Weapon::setType(const std::string &newType) {
    _type = newType; // Update a new weapon type
}
