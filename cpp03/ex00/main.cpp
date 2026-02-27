/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 16:39:50 by hajmoham          #+#    #+#             */
/*   Updated: 2026/02/27 16:43:10 by hajmoham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

int main() {
    ClapTrap Player("Player");
    
    std::cout << std::endl << "Player HP: " << Player.getHitPoints() << ", Energy: " << Player.getEnergyPoints() << std::endl;
    Player.attack("Enemy");
    Player.takeDamage(5);
    Player.beRepaired(3);

    std::cout << std::endl << "Player HP: " << Player.getHitPoints() << ", Energy: " << Player.getEnergyPoints() << std::endl;
    std::cout << std::endl;
    
    // Drain energy
    int Energy = Player.getEnergyPoints();
    for (int i = 0; i < Energy; i++)
        Player.attack("Enemy");
    Player.attack("Enemy"); // Should fail - no energy
    std::cout << "Final Energy: " << Player.getEnergyPoints() << std::endl;
    
    std::cout << std::endl;

    // Test dead state
    ClapTrap dead("Dead");
    dead.takeDamage(10);
    dead.attack("Enemy"); // Should fail - dead
    return 0;
}
