/******************************************************************************/
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FragTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42abudhabi.a    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 13:40:28 by hajmoham          #+#    #+#             */
/*   Updated: 2026/04/13 14:07:55 by hajmoham         ###   ########.fr       */
/*                                                                            */
/******************************************************************************/

#ifndef FRAGTRAP_HPP
#define FRAGTRAP_HPP

#include "ClapTrap.hpp"

/*
Virtual Inheritance: 
    FragTrap and ScavTrap both inherit from ClapTrap, 
    so we use virtual inheritance to ensure that when DiamondTrap inherits from both, 
    it only has one instance of ClapTrap.
*/

class FragTrap : virtual public ClapTrap {
    public:
        FragTrap();
        FragTrap(const std::string &name);
        FragTrap(const FragTrap &copy);
        FragTrap &operator=(const FragTrap &copy);
        ~FragTrap();
        void attack(const std::string &target);
        void highFivesGuys(void);
};

#endif
