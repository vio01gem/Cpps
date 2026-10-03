#include "ShrubberyCreationForm.hpp"
#include <fstream>

// Default constructor
ShrubberyCreationForm::ShrubberyCreationForm()
	: AForm("ShrubberyCreationForm", 145, 137),
	  _target("default")
{
}

// Constructor : calls the AForm constructor with the fixed name and grades (sign 145, exec 137).
ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target)
	: AForm("ShrubberyCreationForm", 145, 137),
	  _target(target)
{
}

// Copy constructor
ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& copy)
	: AForm(copy),
	  _target(copy._target)
{
}

// Assignment operator
ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& copy)
{
	if (this != &copy)
	{
		AForm::operator=(copy); // Let AForm copy its own part (_isSigned).
		_target = copy._target;
	}
	return *this;
}

// Destructor
ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

// executeAction : the real job. No checks here - AForm::execute() already did them.
void ShrubberyCreationForm::executeAction() const
{
	std::string		fileName = _target + "_shrubbery";
	std::ofstream	file(fileName.c_str()); // .c_str() - in C++98, ofstream wants a C string, not a std::string.

	if (!file.is_open())
	{
		std::cerr << "Error: could not create " << fileName << std::endl;
		return;
	}

	file << "       _-_\n";
	file << "    /~~   ~~\\\n";
	file << " /~~         ~~\\\n";
	file << "{               }\n";
	file << " \\  _-     -_  /\n";
	file << "   ~  \\\\ //  ~\n";
	file << "_- -   | | _- _\n";
	file << "  _ -  | |   -_\n";
	file << "      // \\\\\n";

	file.close();
}
