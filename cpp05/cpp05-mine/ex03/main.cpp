#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "Intern.hpp"

/*
    Intern::makeForm(name, target) knows these names:
        "shrubbery creation"   → ShrubberyCreationForm   (sign 145, exec 137)
        "robotomy request"     → RobotomyRequestForm     (sign  72, exec  45)
        "presidential pardon"  → PresidentialPardonForm  (sign  25, exec   5)

    makeForm uses "new" → we must "delete" every form it gives us.
*/

int main()
{
    std::cout << "========== Intern: Example From the Subject ==========\n";
    {
        Intern  someRandomIntern;
        AForm*  rrf;

        rrf = someRandomIntern.makeForm("robotomy request", "Bender");
        if (rrf)
        {
            std::cout << *rrf << std::endl;
            delete rrf;
        }
    }


    std::cout << "\n========== Intern: Create All 3 Forms, Sign and Execute ==========\n";
    try
    {
        Intern      intern;
        Bureaucrat  president("President", 1);
        std::string names[3] = { "shrubbery creation", "robotomy request", "presidential pardon" };

        for (int i = 0; i < 3; i++)
        {
            AForm* form = intern.makeForm(names[i], "Target");

            if (form)
            {
                president.signForm(*form);
                president.executeForm(*form);
                delete form;
            }
            std::cout << std::endl;
        }
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "========== Intern: Unknown Form Name ==========\n";
    {
        Intern  intern;
        AForm*  form = intern.makeForm("coffee request", "Boss");   // not in the list → NULL

        if (form == NULL)
            std::cout << "makeForm returned NULL, nothing to delete." << std::endl;
        delete form;    // delete NULL is safe, does nothing
    }


    std::cout << "\n========== Intern: Form Created, but Bureaucrat Too Low ==========\n";
    try
    {
        Intern      intern;
        Bureaucrat  lowGuy("LowGuy", 150);
        AForm*      form = intern.makeForm("presidential pardon", "Arthur");

        if (form)
        {
            lowGuy.signForm(*form);     // 150 > 25 → can NOT sign
            lowGuy.executeForm(*form);  // not signed → can NOT execute
            delete form;
        }
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }

    return 0;
}
