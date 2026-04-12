/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   DiamondTrap.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 00:00:00 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/12 20:34:50 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "DiamondTrap.hpp"

/*
Short DiamondTrap Implementation Notes:
- DiamondTrap inherits from both FlagTrap and ScavTrap, which both inherit from ClapTrap using virtual inheritance.
- DiamondTrap has its own 'name' attribute, and also uses ClapTrap's name with a "_clap_name" suffix.
- The constructor initializes the ClapTrap part with the name + "_clap_name", and sets the stats according to the problem statement.
- The attack() function is overridden to use ScavTrap's version, which costs 1 energy and has the appropriate message.
*/

DiamondTrap::DiamondTrap() : ClapTrap("Default_DiamondTrap_clap_name"), FlagTrap("Default_DiamondTrap"), 
                             ScavTrap("Default_DiamondTrap"), name("Default_DiamondTrap") {
    hitPoints = 100;        // from FlagTrap
    energyPoints = 50;      // from ScavTrap
    attackDamage = 30;      // from FlagTrap
    std::cout << "DiamondTrap " << name << " constructed." << std::endl;
}

DiamondTrap::DiamondTrap(const std::string &name) : ClapTrap(name + "_clap_name"), FlagTrap(name), 
                                                    ScavTrap(name), name(name) {
    hitPoints = 100;        // from FlagTrap
    energyPoints = 50;      // from ScavTrap
    attackDamage = 30;      // from FlagTrap
    std::cout << "DiamondTrap " << name << " constructed." << std::endl;
}

DiamondTrap::DiamondTrap(const DiamondTrap &copy) : ClapTrap(copy), FlagTrap(copy), ScavTrap(copy), 
                                                    name(copy.name) {
    std::cout << "DiamondTrap " << name << " copy constructed." << std::endl;
}

DiamondTrap &DiamondTrap::operator=(const DiamondTrap &copy) {
    if (this != &copy) {
        ClapTrap::operator=(copy);
        name = copy.name;
    }
    std::cout << "DiamondTrap " << name << " assigned." << std::endl;
    return *this;
}

DiamondTrap::~DiamondTrap() {
    std::cout << "DiamondTrap " << name << " destructed." << std::endl;
}

void DiamondTrap::whoAmI() {
    std::cout << "DiamondTrap name: " << name 
              << " | ClapTrap name: " << ClapTrap::name << std::endl;
}

void DiamondTrap::attack(const std::string &target) {
    ScavTrap::attack(target);
}

const std::string &DiamondTrap::getName() const {
    return name;
}
