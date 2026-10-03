#include "PresidentialPardonForm.hpp"

// Default constructor
PresidentialPardonForm::PresidentialPardonForm()
	: AForm("PresidentialPardonForm", 25, 5),
	  _target("default")
{
}

// Constructor : calls the AForm constructor with the fixed name and grades (sign 25, exec 5).
PresidentialPardonForm::PresidentialPardonForm(const std::string& target)
	: AForm("PresidentialPardonForm", 25, 5),
	  _target(target)
{
}

// Copy constructor
PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm& copy)
	: AForm(copy),
	  _target(copy._target)
{
}

// Assignment operator
PresidentialPardonForm& PresidentialPardonForm::operator=(const PresidentialPardonForm& copy)
{
	if (this != &copy)
	{
		AForm::operator=(copy); // Let AForm copy its own part (_isSigned).
		_target = copy._target;
	}
	return *this;
}

// Destructor
PresidentialPardonForm::~PresidentialPardonForm()
{
}

// executeAction : the real job. No checks here - AForm::execute() already did them.
void PresidentialPardonForm::executeAction() const
{
	std::cout << _target << " has been pardoned by Zaphod Beeblebrox." << std::endl;
}
