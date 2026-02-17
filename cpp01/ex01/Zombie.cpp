#include "Zombie.hpp"

Zombie::Zombie(){
	std::cout << "Constructed" << std::endl;
}

Zombie::~Zombie() {
	std::cout << "Destroyed" << std::endl;
}

void Zombie::announce(void) const {
    std::cout << _name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}

void Zombie::setName(std::string newName) {
    _name = newName;
}