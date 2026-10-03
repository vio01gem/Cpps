#include "AForm.hpp"
#include "Bureaucrat.hpp"

// Default constructor : lowest grades (150), so it's always valid.
AForm::AForm()
    : _name("Default"),
      _isSigned(false),
      _signGrade(150),
      _execGrade(150) {}

// Constructor
AForm::AForm(const std::string& name, int signGrade, int execGrade) 
    : _name(name), 
      _isSigned(false),
      _signGrade(signGrade), 
      _execGrade(execGrade)
{
    if (signGrade < 1 || execGrade < 1)
        throw GradeTooHighException();
    if (signGrade > 150 || execGrade > 150)
        throw GradeTooLowException();
}

// Copy constructor
AForm::AForm(const AForm& copy)
    : _name(copy._name), 
      _isSigned(copy._isSigned), 
      _signGrade(copy._signGrade), 
      _execGrade(copy._execGrade) {}

// Assignment operator
AForm& AForm::operator=(const AForm& copy)
{
    if (this != &copy)
    {
        _isSigned = copy._isSigned;
    }
    return *this;
}

// Destructor
AForm::~AForm(){}

// Getters
const std::string& AForm::getName() const
{
    return _name;
}

int AForm::getSignGrade() const
{
    return _signGrade;
}


int AForm::getExecGrade() const
{
    return _execGrade;
}


bool AForm::getIsSigned() const
{
    return _isSigned;
}

// beSigned function : If bureaucrat grade is good enough → sign.
void AForm::beSigned(const Bureaucrat& bureaucrat)
{
    if (bureaucrat.getGrade() <= _signGrade)
    {
        _isSigned = true;
    }
    else
    {
        throw GradeTooLowException();
    }
}

// execute function : the SAME checks for every form, written only once here.
// If both checks pass → call executeAction(), which runs the child's version (tree / drill / pardon).
void AForm::execute(const Bureaucrat& executor) const
{
    if (!_isSigned)
        throw FormNotSignedException();
    if (executor.getGrade() > _execGrade)
        throw GradeTooLowException();
    executeAction();
}

// Exception what() methods
const char* AForm::GradeTooHighException::what() const throw()
{
    return "AForm grade too high!";
}


const char* AForm::GradeTooLowException::what() const throw()
{
    return "AForm grade too low!";
}


const char* AForm::FormNotSignedException::what() const throw()
{
    return "AForm is not signed!";
}

// Overloaded insertion operator
std::ostream& operator<<(std::ostream& out, const AForm& form)
{
    out << "AForm " << form.getName();
    out << ", signed: " << form.getIsSigned();
    out << ", sign grade: " << form.getSignGrade();
    out << ", execute grade: " << form.getExecGrade();

    return out;
}
