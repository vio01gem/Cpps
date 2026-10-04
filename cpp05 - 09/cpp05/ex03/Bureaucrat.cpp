#include "Bureaucrat.hpp"
#include "AForm.hpp"

// Default constructor : lowest grade (150), so it's always valid.
Bureaucrat::Bureaucrat()
    : _name("Default"), _grade(150) {}

// Constructor
Bureaucrat::Bureaucrat(const std::string& name, int grade)
    : _name(name), _grade(grade)
{
    if (grade < 1)
		throw GradeTooHighException();
	if (grade > 150)
		throw GradeTooLowException();
}

// Copy constructor
Bureaucrat::Bureaucrat(const Bureaucrat& copy)
    : _name(copy._name),
      _grade(copy._grade) {}

// Assignment operator
Bureaucrat& Bureaucrat::operator=(const Bureaucrat& copy)
{
    if (this != &copy)
    {
        _grade = copy._grade;
    }
    return *this;
}

// Destructor
Bureaucrat::~Bureaucrat() {}

// Getters
const std::string& Bureaucrat::getName() const
{
    return _name;
}

int Bureaucrat::getGrade() const
{
    return _grade;
}

// Increment function
void	Bureaucrat::incrementGrade()
{
    if (_grade <= 1)
        throw GradeTooHighException();
    _grade--;
}

// Decrement function
void	Bureaucrat::decrementGrade()
{
    if (_grade >= 150)
        throw GradeTooLowException();
    _grade++;
}

// Sign form function
void Bureaucrat::signForm(AForm& form) const
{
    try
    {
        form.beSigned(*this);

        std::cout << _name 
                  << " signed "
                  << form.getName()
                  << std::endl;
    }
    catch (std::exception& e)
    {
        std::cout << _name
                  << " couldn't sign "
                  << form.getName()
                  << " because "
                  << e.what()
                  << std::endl;
    }
}

// Execute form function : same idea as signForm, but for executing.
// form.execute() throws if something is wrong → we catch it and print the reason.
void Bureaucrat::executeForm(AForm const& form) const
{
    try
    {
        form.execute(*this);

        std::cout << _name
                  << " executed "
                  << form.getName()
                  << std::endl;
    }
    catch (std::exception& e)
    {
        std::cout << _name
                  << " couldn't execute "
                  << form.getName()
                  << " because "
                  << e.what()
                  << std::endl;
    }
}

// Exception what() methods
const char* Bureaucrat::GradeTooHighException::what() const throw()
{
    return "Grade is too high!";
}

// Exception what() methods
const char* Bureaucrat::GradeTooLowException::what() const throw()
{
    return "Grade is too low!";
}

// Overloaded output operator
std::ostream& operator<<(std::ostream& out, const Bureaucrat& bureaucrat)
{
    out << bureaucrat.getName();
    out << ", bureaucrat grade ";
    out << bureaucrat.getGrade();
    out << ".";

    return out;
}
