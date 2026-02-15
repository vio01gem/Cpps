#include "Zombie.hpp"

// The subject asked for us to:
// Create a Zombie class with a constructor, destructor, and an announce method:
// Create TWO ways to make a zombie
// 1. newZombie(name)
// → creates zombie on heap
// → returns pointer
// 2. randomChump(name)
// → creates zombie on stack
// → announces it
// → destroys it when function ends

int main() {
	Zombie* heapZombie = newZombie("Heapster"); // Create a new Zombie on the heap using the `newZombie` function and store its pointer in `heapZombie`.
	heapZombie->announce(); // Call the `announce` method on the heap-allocated Zombie to print its announcement message.
	delete heapZombie; // Deallocate the memory for the heap-allocated Zombie to prevent memory leaks. This will also call the destructor for the Zombie, printing a message that it is destructed.

	randomChump("Stacky"); // Call the `randomChump` function with the name "Stacky". This will create a Zombie on the stack, announce it, and automatically destroy it when the function ends.
	return 0;
}
