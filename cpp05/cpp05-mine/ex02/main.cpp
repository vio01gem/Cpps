#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

/*
    Form                     sign    exec
    ShrubberyCreationForm    145     137
    RobotomyRequestForm       72      45
    PresidentialPardonForm    25       5

    Remember: grade 1 = best, 150 = worst.
    "Grade high enough" means: bureaucrat grade <= form grade.
*/

int main()
{
    // ===================== SHRUBBERY =====================

    std::cout << "========== Shrubbery: Execute WITHOUT Signing ==========\n";
    try
    {
        Bureaucrat bob("Bob", 1);
        ShrubberyCreationForm shrub("home");

        std::cout << shrub << std::endl;

        bob.executeForm(shrub);     // Bob is grade 1, but nobody signed → should fail
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Shrubbery: Signed, but Grade Too Low to Execute ==========\n";
    try
    {
        Bureaucrat lowGuy("LowGuy", 140);
        ShrubberyCreationForm shrub("home");

        lowGuy.signForm(shrub);     // 140 <= 145 → can sign
        lowGuy.executeForm(shrub);  // 140 >  137 → can NOT execute
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Shrubbery: Sign and Execute OK ==========\n";
    try
    {
        Bureaucrat boss("Boss", 100);
        ShrubberyCreationForm shrub("garden");

        boss.signForm(shrub);       // 100 <= 145 → can sign
        boss.executeForm(shrub);    // 100 <= 137 → can execute → creates "garden_shrubbery"

        std::cout << shrub << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    // ===================== ROBOTOMY =====================

    std::cout << "\n========== Robotomy: Grade Too Low to Sign ==========\n";
    try
    {
        Bureaucrat intern("Intern", 100);
        RobotomyRequestForm robot("Bender");

        intern.signForm(robot);     // 100 > 72 → can NOT sign
        intern.executeForm(robot);  // not signed → can NOT execute
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Robotomy: Sign and Execute OK (run 4 times → ~50% success) ==========\n";
    try
    {
        Bureaucrat boss("Boss", 40);
        RobotomyRequestForm robot("Bender");

        boss.signForm(robot);       // 40 <= 72 → can sign
        boss.executeForm(robot);    // 40 <= 45 → can execute
        boss.executeForm(robot);    // same form again - see if the result changes
        boss.executeForm(robot);
        boss.executeForm(robot);
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    // ===================== PRESIDENTIAL PARDON =====================

    std::cout << "\n========== Pardon: Signed, but Grade Too Low to Execute ==========\n";
    try
    {
        Bureaucrat manager("Manager", 20);
        PresidentialPardonForm pardon("Arthur");

        manager.signForm(pardon);       // 20 <= 25 → can sign
        manager.executeForm(pardon);    // 20 >  5  → can NOT execute
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Pardon: Sign and Execute OK ==========\n";
    try
    {
        Bureaucrat president("President", 1);
        PresidentialPardonForm pardon("Arthur");

        president.signForm(pardon);     // 1 <= 25 → can sign
        president.executeForm(pardon);  // 1 <= 5  → can execute
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    // ===================== POLYMORPHISM =====================
    // An AForm* pointer can point to ANY child form.
    // execute() is the same for all, but executeAction() runs the child's version.

    std::cout << "\n========== Polymorphism: AForm* Pointers ==========\n";
    try
    {
        Bureaucrat president("President", 1);
        AForm* forms[3];

        forms[0] = new ShrubberyCreationForm("office");
        forms[1] = new RobotomyRequestForm("Marvin");
        forms[2] = new PresidentialPardonForm("Ford");

        for (int i = 0; i < 3; i++)
        {
            president.signForm(*forms[i]);
            president.executeForm(*forms[i]);
        }

        for (int i = 0; i < 3; i++)
            delete forms[i];        // virtual ~AForm() → the child destructor runs too, no leak
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    return 0;
}
