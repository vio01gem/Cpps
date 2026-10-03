#ifndef WEAPON_HPP
#define WEAPON_HPP

#include <string>

class Weapon {
private:
    std::string _type; // weapon type string

public:
    // Constructor
    Weapon(const std::string &type);

    // Returns a constant reference to the weapon type
    const std::string &getType() const;

    // Sets the weapon type
    void setType(const std::string &newType);
};

#endif
