#include "Zombie.hpp"

#include <iostream>

Zombie::Zombie(std::string name) : _name(name) {
	std::cout << _name << " is constructed" << std::endl;
}

Zombie::~Zombie() {
	std::cout << _name << " is destructed" << std::endl;
}

void Zombie::announce(void) const {
	std::cout << _name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}
