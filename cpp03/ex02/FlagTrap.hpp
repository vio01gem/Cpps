/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FlagTrap.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hajmoham <hajmoham@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/28 13:40:28 by hajmoham          #+#    #+#             */
/*   Updated: 2026/02/28 13:42:53 by hajmoham         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FLAGTRAP_HPP
#define FLAGTRAP_HPP

#include "ClapTrap.hpp"

class FlagTrap : public ClapTrap {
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
