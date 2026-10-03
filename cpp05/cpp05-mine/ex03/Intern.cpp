#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

// Constructor
Intern::Intern() {}

// Copy constructor : Intern has no attributes, so there is nothing to copy.
Intern::Intern(const Intern& copy)
{
    (void)copy;
}

// Assignment operator : same, nothing to copy.
Intern& Intern::operator=(const Intern& copy)
{
    (void)copy;
    return *this;
}

// Destructor
Intern::~Intern() {}

/*
    One small "creator" function per form.
    They all have the SAME shape: take a target, return an AForm*.
    → so we can put them all in ONE array of function pointers.

    "static" here = these functions are only visible inside this .cpp file.
*/
static AForm* createShrubbery(const std::string& target)
{
    return new ShrubberyCreationForm(target);
}

static AForm* createRobotomy(const std::string& target)
{
    return new RobotomyRequestForm(target);
}

static AForm* createPardon(const std::string& target)
{
    return new PresidentialPardonForm(target);
}

/*
    makeForm : two arrays that match by index.

        index    names[i]                  creators[i]
          0      "shrubbery creation"      createShrubbery
          1      "robotomy request"        createRobotomy
          2      "presidential pardon"     createPardon

    Loop over names → when one matches, call the creator at the SAME index.
    This replaces an ugly if / else if / else if / else chain (the subject forbids that).
*/
AForm* Intern::makeForm(const std::string& formName, const std::string& target) const
{
    const std::string names[3] = {
        "shrubbery creation",
        "robotomy request",
        "presidential pardon"
    };

    AForm* (*creators[3])(const std::string&) = { // An array of 3 pointers to functions that take a const std::string& and return an AForm*.
        &createShrubbery,
        &createRobotomy,
        &createPardon
    };

    for (int i = 0; i < 3; i++)
    {
        if (formName == names[i])
        {
            std::cout << "Intern creates " << formName << std::endl;
            return creators[i](target); // Call the matching creator function.
        }
    }

    std::cerr << "Intern couldn't create \"" << formName << "\": this form doesn't exist." << std::endl;
    return NULL;
}
