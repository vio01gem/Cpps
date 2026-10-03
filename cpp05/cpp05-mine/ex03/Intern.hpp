#ifndef INTERN_HPP
#define INTERN_HPP

#include <string>
#include "AForm.hpp"

/*
    Intern - has no name, no grade. Only one job: create forms.

    makeForm("robotomy request", "Bender")
        → looks for "robotomy request" in a list of known names
        → found it → creates a new RobotomyRequestForm("Bender") and returns a pointer to it
        → not found → prints an error and returns NULL

    IMPORTANT: makeForm() uses "new", so whoever gets the pointer must "delete" it.
*/
class Intern
{
	public:
		Intern();
		Intern(const Intern& copy);
		Intern& operator=(const Intern& copy);
		~Intern();

		AForm*	makeForm(const std::string& formName, const std::string& target) const; // Returns a new form, or NULL if the name is unknown.
};

#endif
