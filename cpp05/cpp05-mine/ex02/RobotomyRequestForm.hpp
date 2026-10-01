#ifndef ROBOTOMYREQUESTFORM_HPP
#define ROBOTOMYREQUESTFORM_HPP

#include "AForm.hpp"
#include <string>

// RobotomyRequestForm - sign grade 72, exec grade 45
// When executed: makes drilling noises, then 50% success / 50% fail.
class RobotomyRequestForm : public AForm // ": public AForm" - it IS an AForm, so it gets name, grades, beSigned(), execute()...
{
	private:
		std::string _target; // Who gets robotomized. Example: "Bender"

	protected:
		void executeAction() const; // Our version of AForm's pure virtual function: drill + 50% chance.

	public:
		RobotomyRequestForm();
		RobotomyRequestForm(const std::string& target); // Only ONE parameter: the target (the grades are fixed: 72 / 45).
		RobotomyRequestForm(const RobotomyRequestForm& copy);
		RobotomyRequestForm& operator=(const RobotomyRequestForm& copy);
		~RobotomyRequestForm();
};

#endif
