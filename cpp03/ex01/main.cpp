/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 17:27:26 by hajmoham          #+#    #+#             */
/*   Updated: 2026/02/27 17:28:55 by hajmoham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScavTrap.hpp"

int main() {
    ScavTrap Player("Player");
    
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
    ScavTrap dead("Dead");
    dead.takeDamage(10);
    dead.attack("Enemy"); // Should fail - dead
    return 0;
}
