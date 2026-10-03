/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/12 00:00:00 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/13 14:00:36 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "DiamondTrap.hpp"

/*
 * HOW DIAMONDTRAP WORKS (ex03 - THE DIAMOND PROBLEM):
 * ---------------------------------------------------
 * Initial Stats: 100 HP, 50 Energy, 30 Attack Damage
 * Names: DiamondTrap has TWO names:
 *   - Private 'name' attribute (the DiamondTrap's own name)
 *   - ClapTrap::name (the base name with "_clap_name" suffix)
 *
 * Inherited from both FragTrap AND ScavTrap:
 * attack()              -> ScavTrap version (costs 1 energy)
 * takeDamage()          -> Reduces HP (no cost)
 * beRepaired()          -> Costs 1 energy, adds HP
 * guardGate()           -> ScavTrap special ability (Gate keeper mode)
 * highFivesGuys()       -> FragTrap special ability (high fives!)
 * whoAmI()              -> DiamondTrap unique function (displays both names)
 *
 * Virtual inheritance ensures ClapTrap is created ONCE, not twice!
 */

static void printStatus(const DiamondTrap &robot) {
    std::cout << robot.getName()
              << " | HP: " << robot.getHitPoints()
              << " | Energy: " << robot.getEnergyPoints()
              << " | AD: " << robot.getAttackDamage()
              << std::endl;
}

int main() {
    std::cout << std::endl << "=== CONSTRUCTION ===" << std::endl;
    DiamondTrap hybrid("Hybrid");

    std::cout << std::endl << "=== INITIAL STATE ===" << std::endl;
    hybrid.whoAmI();
    printStatus(hybrid);

    std::cout << std::endl << "=== BASIC ACTIONS ===" << std::endl;
    hybrid.attack("Enemy");
    hybrid.takeDamage(20);
    hybrid.beRepaired(10);
    printStatus(hybrid);

    std::cout << std::endl << "=== INHERITED SPECIAL ABILITIES ===" << std::endl;
    hybrid.guardGate();      // ScavTrap ability
    hybrid.highFivesGuys();  // FragTrap ability
    hybrid.whoAmI();         // DiamondTrap unique abilty

    std::cout << std::endl << "=== DRAIN ALL ENERGY ===" << std::endl;
    unsigned int energy = hybrid.getEnergyPoints();
    for (unsigned int i = 0; i < energy; i++) {
        hybrid.attack("Enemy");
    }
    printStatus(hybrid);

    std::cout << std::endl << "=== ACTIONS WITH NO ENERGY ===" << std::endl;
    hybrid.attack("Enemy");      // should fail (0 energy)
    hybrid.beRepaired(10);       // should fail (0 energy)
    hybrid.guardGate();          // can still invoke

    std::cout << std::endl << "=== DESTROY DIAMONDTRAP ===" << std::endl;
    hybrid.takeDamage(200);      // HP goes to 0
    hybrid.attack("Enemy");      // should fail (dead)
    hybrid.whoAmI();             // still shows the two names
    printStatus(hybrid);

    std::cout << std::endl << "=== DESTRUCTION ===" << std::endl;
    return 0;
}
