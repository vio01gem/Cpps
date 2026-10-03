#ifndef AFORM_HPP
#define AFORM_HPP

#include <iostream>
#include <string>
#include <exception>

class Bureaucrat;

/*
    AForm = "Abstract Form"
    - It has a PURE VIRTUAL function (= 0), so you can NOT create an AForm directly.
    - You can only create its children: ShrubberyCreationForm, RobotomyRequestForm, PresidentialPardonForm.

    How executing works:
        bureaucrat.executeForm(form)
              |
              v
        form.execute(bureaucrat)      <- written ONCE here in AForm: checks signed + grade
              |
              v
        executeAction()               <- written in EACH child: does the actual job (tree, drill, pardon)
*/
class AForm
{
	private:
		const std::string	_name;
        bool                _isSigned;
		const int			_signGrade;
        const int			_execGrade;

	protected:
		virtual void		executeAction() const = 0; // PURE VIRTUAL - each child form MUST write its own version. This "= 0" is what makes AForm abstract.

	public:
		AForm(); // Default constructor - needed for Orthodox Canonical Form.
        AForm(const std::string& name, int signGrade, int execGrade);
		AForm(const AForm& copy);
		AForm& operator=(const AForm& copy);
		virtual ~AForm(); // virtual - so "delete formPointer;" also calls the CHILD's destructor, not only AForm's.

		const std::string&	getName() const; // const std::string& - Refrence to a string and non-modifiable (const).
		int					getSignGrade() const; // getGrade() const - This function promises it won't modify the object.
		int					getExecGrade() const; // getGrade() const - This function promises it won't modify the object.
		bool				getIsSigned() const; // getIsSigned() const - This function promises it won't modify the object.
		void				beSigned(const Bureaucrat& bureaucrat); // beSigned() - NOT const, because it changes _isSigned.
		void				execute(const Bureaucrat& executor) const; // Checks the rules, then calls executeAction(). Throws if a rule is broken.

		class GradeTooHighException : public std::exception // GradeTooHighException is inheriting the behaviour of std::exception class
		{
		public:
			virtual const char* what() const throw(); // Overrides std::exception::what() to return a const char* to our own error message.
		};

		class GradeTooLowException : public std::exception
		{
		public:
			virtual const char* what() const throw();
		};

		class FormNotSignedException : public std::exception // Thrown when someone tries to execute a form that nobody signed yet.
		{
		public:
			virtual const char* what() const throw();
		};
};
std::ostream& operator<<(std::ostream& out, const AForm& form);

#endif
