#include "Form.hpp"
#include "Bureaucrat.hpp"

// Default constructor : lowest grades (150), so it's always valid.
Form::Form()
    : _name("Default"),
      _isSigned(false),
      _signGrade(150),
      _execGrade(150) {}

// Constructor
Form::Form(const std::string& name, int signGrade, int execGrade) 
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
Form::Form(const Form& copy)
    : _name(copy._name), 
      _isSigned(copy._isSigned), 
      _signGrade(copy._signGrade), 
      _execGrade(copy._execGrade) {}

// Assignment operator
Form& Form::operator=(const Form& copy)
{
    if (this != &copy)
    {
        _isSigned = copy._isSigned;
    }
    return *this;
}

// Destructor
Form::~Form(){}

// Getters
const std::string& Form::getName() const
{
    return _name;
}

int Form::getSignGrade() const
{
    return _signGrade;
}


int Form::getExecGrade() const
{
    return _execGrade;
}


bool Form::getIsSigned() const
{
    return _isSigned;
}

// beSigned function : If bureaucrat grade is good enough → sign.
void Form::beSigned(const Bureaucrat& bureaucrat)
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

// Exception what() methods
const char* Form::GradeTooHighException::what() const throw()
{
    return "Form grade too high!";
}


const char* Form::GradeTooLowException::what() const throw()
{
    return "Form grade too low!";
}

// Overloaded insertion operator
std::ostream& operator<<(std::ostream& out, const Form& form)
{
    out << "Form " << form.getName();
    out << ", signed: " << form.getIsSigned();
    out << ", sign grade: " << form.getSignGrade();
    out << ", execute grade: " << form.getExecGrade();

    return out;
}
