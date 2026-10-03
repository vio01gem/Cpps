#include "Bureaucrat.hpp"
#include "Form.hpp"

/*
    Higher than  - can sign and execute all forms
    Rank 150 
*/

int main()
{
    std::cout << "========== Normal Form Construction ==========\n";
    try
    {
        Form tax("Tax Form", 20, 10);

        std::cout << tax << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Form Grade Too High ==========\n";
    try
    {
        Form invalidHigh("Invalid High Form", 0, 10);

        std::cout << invalidHigh << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Form Grade Too Low ==========\n";
    try
    {
        Form invalidLow("Invalid Low Form", 151, 10);

        std::cout << invalidLow << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Bureaucrat Cannot Sign ==========\n";
    try
    {
        Bureaucrat bob("Bob", 50);
        Form important("Important Form", 20, 10);

        std::cout << bob << std::endl;
        std::cout << important << std::endl;

        bob.signForm(important);

        std::cout << important << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Bureaucrat Can Sign ==========\n";
    try
    {
        Bureaucrat boss("Boss", 10);
        Form important("Important Form", 20, 10);

        std::cout << boss << std::endl;
        std::cout << important << std::endl;

        boss.signForm(important);

        std::cout << important << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Copy Constructor ==========\n";
    try
    {
        Form original("Original Form", 30, 20);

        Bureaucrat boss("Boss", 10);
        boss.signForm(original);

        Form copy(original);

        std::cout << "Original: " << original << std::endl;
        std::cout << "Copy:     " << copy << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    std::cout << "\n========== Assignment Operator ==========\n";
    try
    {
        Form first("First Form", 50, 30);
        Form second("Second Form", 20, 10);

        Bureaucrat boss("Boss", 10);

        boss.signForm(first);

        std::cout << "Before assignment:" << std::endl;
        std::cout << first << std::endl;
        std::cout << second << std::endl;

        second = first;

        std::cout << "After assignment:" << std::endl;
        std::cout << first << std::endl;
        std::cout << second << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception caught: " << e.what() << std::endl;
    }


    return 0;
}