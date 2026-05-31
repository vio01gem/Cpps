/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mthodi <mthodi@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/23 13:04:14 by mthodi            #+#    #+#             */
/*   Updated: 2025/07/30 00:16:25 by mthodi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Bureaucrat.hpp"
#include "Form.hpp"

int main() {
	try {
		Bureaucrat alice("Alice", 50);
		Bureaucrat bob("Bob", 120);

		Form taxForm("TaxForm", 100, 50);
		std::cout << taxForm << std::endl;

		bob.signForm(taxForm); // too low
		alice.signForm(taxForm); // should succeed

		std::cout << taxForm << std::endl;
	} catch (std::exception& e) {
		std::cerr << "Exception caught: " << e.what() << std::endl;
	}
	return 0;
}
