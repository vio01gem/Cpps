#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "Intern.hpp"
#include <iostream>
#include <ctime>

int main() {
    std::srand(std::time(0));
    
    // Test 1: Create an Intern
    Intern someRandomIntern;
    
    // Test 2: Create forms using Intern
    std::cout << "\n=== Creating forms with Intern ===" << std::endl;
    
    AForm* form1 = someRandomIntern.makeForm("shrubbery creation", "home");
    AForm* form2 = someRandomIntern.makeForm("robotomy request", "Bender");
    AForm* form3 = someRandomIntern.makeForm("presidential pardon", "Ford");
    
    // Test 3: Try to create invalid form
    // AForm* form4 = someRandomIntern.makeForm("invalid form", "nowhere");
    
    // Test 4: Bureaucrat signs and executes forms
    std::cout << "\n=== Bureaucrat testing forms ===" << std::endl;
    Bureaucrat boss("Boss", 1);
    
    if (form1) {
        boss.signForm(*form1);
        boss.executeForm(*form1);
        delete form1;
    }
    
    if (form2) {
        boss.signForm(*form2);
        boss.executeForm(*form2);
        delete form2;
    }
    
    if (form3) {
        boss.signForm(*form3);
        boss.executeForm(*form3);
        delete form3;
    }
    
    // Test 5: More Intern testing with different cases
    std::cout << "\n=== Additional Intern tests ===" << std::endl;
    
    Intern intern2;
    AForm* form5 = intern2.makeForm("robotomy request", "R2D2");
    if (form5) {
        Bureaucrat midLevel("Mid", 50);
        midLevel.signForm(*form5);
        midLevel.executeForm(*form5);
        delete form5;
    }
    
    return 0;
}