/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mthodi <mthodi@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 23:57:49 by mthodi            #+#    #+#             */
/*   Updated: 2025/07/30 03:08:23 by mthodi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <ctime>

int main() {
	std::srand(std::time(0));

	Bureaucrat alice("Alice", 1);
	Bureaucrat bob("Bob", 140);

	ShrubberyCreationForm shrub("garden");
	RobotomyRequestForm robo("Bender");
	PresidentialPardonForm pardon("Rick");

	alice.signForm(shrub);
	alice.signForm(robo);
	alice.signForm(pardon);

	alice.executeForm(shrub);
	alice.executeForm(robo);
	alice.executeForm(pardon);

	bob.signForm(shrub); // should fail
	bob.executeForm(shrub); // should also fail

	return 0;
}
