/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FlagTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 13:40:28 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/12 20:16:23 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#ifndef FLAGTRAP_HPP
#define FLAGTRAP_HPP

#include "ClapTrap.hpp"

/*
Virtual Inheritance: 
    FlagTrap and ScavTrap both inherit from ClapTrap, 
    so we use virtual inheritance to ensure that when DiamondTrap inherits from both, 
    it only has one instance of ClapTrap.
*/

class FlagTrap : virtual public ClapTrap {
    public:
        FlagTrap();
        FlagTrap(const std::string &name);
        FlagTrap(const FlagTrap &copy);
        FlagTrap &operator=(const FlagTrap &copy);
        ~FlagTrap();
        void attack(const std::string &target);
        void highFivesGuys(void);
};

#endif
