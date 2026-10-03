#include "Cat.hpp"

Cat::Cat() : Animal(), brain(new Brain()) {
    type = "Cat";
    std::cout << "[Cat] Default constructor called" << std::endl;
}

Cat::Cat(const Cat &other) : Animal(other), brain(new Brain(*other.brain)) {
    type = other.type;
    std::cout << "[Cat] Copy constructor called" << std::endl;
}

Cat &Cat::operator=(const Cat &other) {
    if (this != &other) {
        Animal::operator=(other);
        *brain = *other.brain;
        type = other.type;
    }
    std::cout << "[Cat] Copy assignment operator called" << std::endl;
    return *this;
}

Cat::~Cat() {
    delete brain;
    std::cout << "[Cat] Destructor called" << std::endl;
}

void Cat::makeSound() const {
    std::cout << "[Cat] Meow~" << std::endl;
}

void Cat::setIdea(int index, const std::string &idea) {
    brain->setIdea(index, idea);
}

const std::string &Cat::getIdea(int index) const {
    return brain->getIdea(index);
}
