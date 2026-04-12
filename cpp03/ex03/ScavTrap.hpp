/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScavTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 17:14:41 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/12 20:16:36 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#ifndef SCAVTRAP_HPP
#define SCAVTRAP_HPP

#include "ClapTrap.hpp"

/*
Virtual Inheritance: 
    FlagTrap and ScavTrap both inherit from ClapTrap, 
    so we use virtual inheritance to ensure that when DiamondTrap inherits from both, 
    it only has one instance of ClapTrap.
*/

class ScavTrap : virtual public ClapTrap {
public:
    ScavTrap();
    ScavTrap(const std::string &name);
    ScavTrap(const ScavTrap &copy);
    ScavTrap &operator=(const ScavTrap &other);
    ~ScavTrap();
    void attack(const std::string &target);
    void guardGate();
};

#endif
