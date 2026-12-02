#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Intern.hpp"
#include "Bureaucrat.hpp"

int main()
{
    std::srand(std::time(NULL));
    Intern intern;
    Bureaucrat boss("boss", 1);
    const char* names[5] = { "shrubbery creation", "robotomy request",
                             "presidential pardon", "coffee request", "" };

    for (int i = 0; i < 5; i++)
    {
        AForm* form = intern.makeForm(names[i], "Hello");
        if (form)
        {
            boss.signForm(*form);
            boss.executeForm(*form);
            delete form;
        }
    }
    return 0;
}