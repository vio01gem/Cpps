/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FlagTrap.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 13:42:57 by hajmoham          #+#    #+#             */
/*   Updated: 2026/02/28 13:51:37 by hajmoham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FlagTrap.hpp"

FlagTrap::FlagTrap() : ClapTrap("Default_FlagTrap") {
    hitPoints = 100;
    energyPoints = 100;
    attackDamage = 30;
    std::cout << "FlagTrap " << name << " constructed." << std::endl;
}

FlagTrap::FlagTrap(const std::string &name) : ClapTrap(name) {
    hitPoints = 100;
    energyPoints = 100;
    attackDamage = 30;
    std::cout << "FlagTrap " << name << " constructed." << std::endl;
}

FlagTrap::FlagTrap(const FlagTrap &copy) : ClapTrap(copy) {
    std::cout << "FlagTrap " << name << " copied." << std::endl;
}

FlagTrap &FlagTrap::operator=(const FlagTrap &copy) {
    ClapTrap::operator=(copy);
    std::cout << "FlagTrap " << name << " assigned." << std::endl;
    return *this;
}

FlagTrap::~FlagTrap() {
    std::cout << "FlagTrap " << name << " destructed." << std::endl;
}

void FlagTrap::attack(const std::string &target) {
    if (energyPoints == 0 || hitPoints == 0) {
        std::cout << "FlagTrap " << name << " cannot attack due to lack of energy or hit points." << std::endl;
        return;
    }
    std::cout << "FlagTrap " << name << " attacks " << target << ", causing " << attackDamage << " points of damage!" << std::endl;
    energyPoints--;
}

void FlagTrap::highFivesGuys(void) {
    std::cout << "FlagTrap " << name << " requests high fives!" << std::endl;
}