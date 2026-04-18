/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/18 03:39:46 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/18 18:11:54 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "Animal.hpp"
#include "Cat.hpp"
#include "Dog.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"

/*
What is this Ex00 about?
- Understand the concept of polymorphism in C++.
    Polymorphism allows us to treat objects of different classes through  
    a common interface, typically using pointers or references to a base class. 
    This enables dynamic method dispatch, where the appropriate method is called 
    based on the actual type of the object at runtime.
    
- Implement a class hierarchy with virtual functions.
- Demonstrate the use of virtual destructors. 
*/

int main() {
    // Test basic polymorphism
    const Animal *meta = new Animal(); 
    const Animal *dog = new Dog();
    const Animal *cat = new Cat();

    std::cout <<"Type: " << dog->getType() << std::endl;
    std::cout << "Type: " << cat->getType() << std::endl;
    
    std::cout << std::endl << "Animal makes sound: ";
    meta->makeSound();
    std::cout << "Dog makes sound: ";
    dog->makeSound();
    std::cout << "Cat makes sound: ";
    cat->makeSound();

    delete meta;
    delete dog;
    delete cat;

    // Test wrong polymorphism
    const WrongAnimal *wrongMeta = new WrongAnimal();
    const WrongAnimal *wrongCat = new WrongCat();

    std::cout << "WrongAnimal Type: " << wrongMeta->getType() << std::endl;
    std::cout << "WrongCat Type: " << wrongCat->getType() << std::endl;
    
    std::cout << std::endl << "WrongAnimal makes sound: ";
    wrongMeta->makeSound();
    std::cout << "WrongCat makes sound: ";
    wrongCat->makeSound();

    delete wrongMeta;
    delete wrongCat;

    // More test with an array of animals
    Animal *animals[4];
    animals[0] = new Dog();
    animals[1] = new Cat();
    animals[2] = new Dog();
    animals[3] = new Cat();

    for (int i = 0; i < 4; i++) {
        std::cout << "animals[" << i << "] type: " << animals[i]->getType() << std::endl;
        animals[i]->makeSound();
    }

    for (int i = 0; i < 4; i++) {
        delete animals[i];
    }
    
    return 0;
}
