#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"
#include "Brain.hpp"

// Ex01 goal:
// 1) Dog/Cat own a Brain allocated with new.
// 2) Deleting through Animal* must call the right destructors.
// 3) Copying Dog/Cat must be deep (different Brain content after copy edits).

int main() {

    // Test polymorphism array
    const int N = 6;
    Animal *animals[N];

    for (int i = 0; i < N / 2; i++) {
        animals[i] = new Dog();
    }
    for (int i = N / 2; i < N; i++) {
        animals[i] = new Cat();
    }

    for (int i = 0; i < N; i++) {
        std::cout << "animals[" << i << "] type: " << animals[i]->getType() << std::endl;
        animals[i]->makeSound();
    }

    for (int i = 0; i < N; i++) {
        delete animals[i];
    }
    
    // Deep Copy Testing (Dog)
    Dog baseDog;
    baseDog.setIdea(0, "Protect the house");
    Dog copiedDog(baseDog);

    std::cout << "Before change -> base: " << baseDog.getIdea(0)
              << " | copy: " << copiedDog.getIdea(0) << std::endl;

    copiedDog.setIdea(0, "Play in the park");

    std::cout << "After change  -> base: " << baseDog.getIdea(0)
              << " | copy: " << copiedDog.getIdea(0) << std::endl;

    // Deep Copy Testing (Cat)
    Cat baseCat;
    baseCat.setIdea(0, "Sleep on the sofa");
    Cat assignedCat;
    assignedCat = baseCat;

    std::cout << "Before change -> base: " << baseCat.getIdea(0)
              << " | copy: " << assignedCat.getIdea(0) << std::endl;

    assignedCat.setIdea(0, "Watch birds by window");

    std::cout << "After change  -> base: " << baseCat.getIdea(0)
              << " | copy: " << assignedCat.getIdea(0) << std::endl;

    // Subject test
    const Animal *j = new Dog();
    const Animal *i = new Cat();
    delete j;
    delete i;

    return 0;
}
