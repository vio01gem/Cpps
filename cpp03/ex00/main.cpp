/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 16:39:50 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/11 22:31:59 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#include "ClapTrap.hpp"

/*
 * HOW CLAPTRAP WORKS:
 * -------------------
 * Initial Stats: 10 HP, 10 Energy, 0 Attack Damage
 * 
 * attack()     -> Costs 1 energy (needs HP > 0 and Energy > 0)
 * takeDamage() -> Reduces HP by amount (no cost)
 * beRepaired() -> Costs 1 energy, adds amount to HP (needs HP > 0 and Energy > 0)
 * 
 * When HP = 0 or Energy = 0 → ClapTrap cannot attack or repair
 */

static void printStatus(const ClapTrap &player) {
    std::cout << player.getName()
              << " | HP: " << player.getHitPoints()
              << " | Energy: " << player.getEnergyPoints()
              << " | AD: " << player.getAttackDamage()
              << std::endl;
}
 
int main() {
    ClapTrap Player("Player");
    
    // Initial status
    printStatus(Player);
    
    // Basic actions
    Player.attack("Enemy");
    Player.takeDamage(5);
    Player.beRepaired(3);
    printStatus(Player);
    
    // Drain energy
    int Energy = Player.getEnergyPoints();
    for (int i = 0; i < Energy; i++){
        Player.attack("Enemy"); 
        std::cout << "Energy left: " << Player.getEnergyPoints() << std::endl;
    }
    printStatus(Player);
    
    // Try to attack with no energy
    Player.attack("Enemy"); // Should fail - no energy
    std::cout << "Final Energy: " << Player.getEnergyPoints() << std::endl;
    
    std::cout << std::endl;

    // Test dead state
    ClapTrap dead("Dead");
    dead.takeDamage(10);
    dead.attack("Enemy"); // Should fail immediately - dead
    
    return 0;
}

//Main differences from ex00 to ex01:
//Ex00: Attack Damage is 0 and when the ClapTrap is attack()ed then it will only lose enegy and not HP
//      Attack cant have any effect directly on HP, but each Attack can reduce Energy.
//Ex01: Attack Damage is 20 and when ScavTrap is attack()ed then it will lose HP and energy.
//      Attack will directly reduce the HP.
