#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include <iostream>
#include <string>
#include <exception>

class AForm; // Forward declaration of the AForm class to avoid circular dependency

class Bureaucrat
{
	private:
		const std::string	_name;
		int					_grade;

	public:
		Bureaucrat(); // Default constructor - needed for Orthodox Canonical Form.
        Bureaucrat(const std::string& name, int grade);
		Bureaucrat(const Bureaucrat& copy);
		Bureaucrat& operator=(const Bureaucrat& copy);
		~Bureaucrat();

		const std::string&	getName() const; // const std::string& - Refrence to a string and non-modifiable (const).
		int					getGrade() const; // getGrade() const - This function promises it won't modify the object.
		void				incrementGrade();
		void				decrementGrade();
		void				signForm(AForm& form) const; // signForm() const - This function promises it won't modify the object.
		void				executeForm(AForm const& form) const; // Tries form.execute(*this) and prints if it worked or why it failed.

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
};
std::ostream& operator<<(std::ostream& out, const Bureaucrat& bureaucrat); 
// we need to OVERLOAD operators so that it can be used to print our objects in a readable way. 
//This function is called operator<< It takes:
	// - an output stream (out) like std::cout
	// - a Bureaucrat to print
//and returns the same output stream.
#endif
