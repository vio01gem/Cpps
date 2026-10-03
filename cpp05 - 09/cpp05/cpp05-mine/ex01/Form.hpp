#ifndef FORM_HPP
#define FORM_HPP

#include <iostream>
#include <string>
#include <exception>

class Bureaucrat;

class Form
{
	private:
		const std::string	_name;
        bool                _isSigned;
		const int			_signGrade;
        const int			_execGrade;


	public:
		Form(); // Default constructor - needed for Orthodox Canonical Form.
        Form(const std::string& name, int signGrade, int execGrade);
		Form(const Form& copy);
		Form& operator=(const Form& copy);
		~Form();

		const std::string&	getName() const; // const std::string& - Refrence to a string and non-modifiable (const).
		int					getSignGrade() const; // getGrade() const - This function promises it won't modify the object.
		int					getExecGrade() const; // getGrade() const - This function promises it won't modify the object.
		bool				getIsSigned() const; // getIsSigned() const - This function promises it won't modify the object.
		void				beSigned(const Bureaucrat& bureaucrat); // beSigned() const - This function promises it won't modify the object.
        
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
std::ostream& operator<<(std::ostream& out, const Form& form); 

#endif