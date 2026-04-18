#include "AAnimal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"
#include "Brain.hpp"

// Ex02 goal:
// - Base class is abstract (AAnimal cannot be instantiated).
// - Polymorphism still works through AAnimal pointers.
// - Dog/Cat copies remain deep copies (Brain is not shared).

int main() {

    // Test polymorphism
    const AAnimal *dog = new Dog();
    const AAnimal *cat = new Cat();

    std::cout << dog->getType() << " makes sound: ";
    dog->makeSound();
    std::cout << cat->getType() << " makes sound: ";
    cat->makeSound();

    delete dog;
    delete cat;

    // Abstract class test          
    // Should not work
    /*
    const Animal* meta = new Animal();
    meta->makeSound();
    delete meta;
    */

    return 0;
}
