#include "RobotomyRequestForm.hpp"
#include <cstdlib> // std::rand, std::srand
#include <ctime>   // std::time

// Default constructor
RobotomyRequestForm::RobotomyRequestForm()
	: AForm("RobotomyRequestForm", 72, 45),
	  _target("default")
{
}

// Constructor : calls the AForm constructor with the fixed name and grades (sign 72, exec 45).
RobotomyRequestForm::RobotomyRequestForm(const std::string& target)
	: AForm("RobotomyRequestForm", 72, 45),
	  _target(target)
{
}

// Copy constructor
RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm& copy)
	: AForm(copy),
	  _target(copy._target)
{
}

// Assignment operator
RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm& copy)
{
	if (this != &copy)
	{
		AForm::operator=(copy); // Let AForm copy its own part (_isSigned).
		_target = copy._target;
	}
	return *this;
}

// Destructor
RobotomyRequestForm::~RobotomyRequestForm()
{
}

// executeAction : the real job. No checks here - AForm::execute() already did them.
void RobotomyRequestForm::executeAction() const
{
	static bool seeded = false; // static - keeps its value between calls, so we seed only ONCE.

	if (!seeded)
	{
		std::srand(std::time(NULL)); // Seed with the current time → different random numbers each run.
		seeded = true;
	}

	std::cout << "* BZZZZZZ... DRRRRRRR... BZZZZZ *" << std::endl;

	if (std::rand() % 2 == 0) // rand() % 2 gives 0 or 1 → 50% chance
		std::cout << _target << " has been robotomized successfully!" << std::endl;
	else
		std::cout << "The robotomy on " << _target << " failed." << std::endl;
}
