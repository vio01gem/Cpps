#ifndef PRESIDENTIALPARDONFORM_HPP
#define PRESIDENTIALPARDONFORM_HPP

#include "AForm.hpp"
#include <string>

// PresidentialPardonForm - sign grade 25, exec grade 5
// When executed: says that <target> has been pardoned by Zaphod Beeblebrox.
class PresidentialPardonForm : public AForm // ": public AForm" - it IS an AForm, so it gets name, grades, beSigned(), execute()...
{
	private:
		std::string _target; // Who gets pardoned. Example: "Arthur"

	protected:
		void executeAction() const; // Our version of AForm's pure virtual function: prints the pardon.

	public:
		PresidentialPardonForm();
		PresidentialPardonForm(const std::string& target); // Only ONE parameter: the target (the grades are fixed: 25 / 5).
		PresidentialPardonForm(const PresidentialPardonForm& copy);
		PresidentialPardonForm& operator=(const PresidentialPardonForm& copy);
		~PresidentialPardonForm();
};

#endif
