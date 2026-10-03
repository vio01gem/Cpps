#include "Zombie.hpp"

Zombie* newZombie(std::string name) {
	Zombie* zombie = new Zombie(name);  // (new): Allocate a new Zombie on the heap and return its pointer.
	return zombie;
}
// Extra Note:
// the return in single line can also be written as:
// return new Zombie(name);
// did as above for better readability and to avoid confusion with the return type of the function.