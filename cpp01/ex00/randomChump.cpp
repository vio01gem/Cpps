#include "Zombie.hpp"

void randomChump(std::string name) {
	Zombie zoobie(name);
	zoobie.announce();
}

// Here: 
// `randomChump` is a function that creates a local `Zombie` object named `zoobie` with the given name.
// The `announce` method is called on `zoobie`, which will print the zombie's announcement message.
// When the function `randomChump` ends, the destructor for `zoobie` will be called automatically, and the zombie will be destroyed.
// SO: 
// 	The `randomChump` function does not return anything, and the `Zombie` object is created on the stack, so it will be automatically destroyed when the function scope ends.