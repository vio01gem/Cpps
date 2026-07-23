#include "Bureaucrat.hpp"
#include <iostream>

int main()
{
    std::cout << "========== Normal Construction ==========\n";
    try
    {
        Bureaucrat bob("Bob", 50);
        std::cout << bob << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n========== Constructor Too High ==========\n";
    try
    {
        Bureaucrat high("High", 0);
        std::cout << high << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n========== Constructor Too Low ==========\n";
    try
    {
        Bureaucrat low("Low", 151);
        std::cout << low << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n========== Increment Too High ==========\n";
    try
    {
        Bureaucrat boss("Boss", 1);

        std::cout << boss << std::endl;

        boss.incrementGrade();

        std::cout << boss << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    std::cout << "\n========== Decrement Too Low ==========\n";
    try
    {
        Bureaucrat intern("Intern", 150);

        std::cout << intern << std::endl;

        intern.decrementGrade();

        std::cout << intern << std::endl;
    }
    catch (std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}