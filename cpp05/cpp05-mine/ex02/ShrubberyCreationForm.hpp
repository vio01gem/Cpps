#ifndef SHRUBBERYCREATIONFORM_HPP
#define SHRUBBERYCREATIONFORM_HPP

#include "AForm.hpp"
#include <string>

// ShrubberyCreationForm - sign grade 145, exec grade 137
// When executed: creates a file "<target>_shrubbery" with ASCII trees inside.
class ShrubberyCreationForm : public AForm // ": public AForm" - it IS an AForm, so it gets name, grades, beSigned(), execute()...
{
	private:
		std::string _target; // Who/where the form is for. Example: "home" → file "home_shrubbery"

	protected:
		void executeAction() const; // Our version of AForm's pure virtual function: writes the trees.

	public:
		ShrubberyCreationForm();
		ShrubberyCreationForm(const std::string& target); // Only ONE parameter: the target (the grades are fixed: 145 / 137).
		ShrubberyCreationForm(const ShrubberyCreationForm& copy);
		ShrubberyCreationForm& operator=(const ShrubberyCreationForm& copy);
		~ShrubberyCreationForm();
};

#endif
