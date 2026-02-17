#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

#include <iostream>
#include <string>
#include <sstream>

class Zombie {
    private:
        std::string _name;

    public:
        Zombie();
        ~Zombie();

        void announce(void) const;
        void setName(std::string newName); // Setter to initialize the name
};

Zombie* zombieHorde(int N, std::string name); // Function prototype for creating a horde of zombies

#endif
