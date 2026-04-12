/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 17:27:26 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/11 22:33:07 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "FlagTrap.hpp"

/*
 * HOW FLAGTRAP WORKS (ex02):
 * ---------------------------
 * Initial Stats: 100 HP, 100 Energy, 30 Attack Damage
 *
 * attack()        -> Costs 1 energy (needs HP > 0 and Energy > 0)
 * takeDamage()    -> Reduces HP by amount (no energy cost)
 * beRepaired()    -> Costs 1 energy, adds amount to HP
 * highFivesGuys() -> FlagTrap unique ability
 *
 * Key difference from ex01:
 * FlagTrap has higher Energy and Attack Damage, and can request high fives.
 */

static void printStatus(const FlagTrap &robot) {
    std::cout << robot.getName()
              << " | HP: " << robot.getHitPoints()
              << " | Energy: " << robot.getEnergyPoints()
              << " | AD: " << robot.getAttackDamage()
              << std::endl;
}

int main() {
    FlagTrap player("Player");

    // Initial status
    printStatus(player);

    // Basic actions
    player.attack("Enemy");
    player.takeDamage(40);
    player.beRepaired(20);
    printStatus(player);

    std::cout << std::endl << "FlagTrap special ability:" << std::endl;
    player.highFivesGuys();

    // Drain energy
    int energy = player.getEnergyPoints();
    for (int i = 0; i < energy; i++) {
        player.attack("Enemy");
        std::cout << "Energy left: " << player.getEnergyPoints() << std::endl;
    }
    printStatus(player);

    // Try actions with no energy
    player.attack("Enemy");      // should fail (0 energy)
    player.beRepaired(10);        // should fail (0 energy)

    // Destroy FlagTrap and try again
    player.takeDamage(200);       // HP goes to 0
    player.attack("Enemy");      // should fail (dead)
    player.highFivesGuys();       // current implementation still prints message
    printStatus(player);

    return 0;
}

//Main differences from ex01 to ex02:
//Ex01: Attack Damage is 20, Energy is 50, and ScavTrap has guardGate().
//Ex02: Attack Damage is 30, Energy is 100, and FlagTrap has highFivesGuys().
