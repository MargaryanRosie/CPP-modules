#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

Intern::Intern()
{
}

Intern::Intern(const Intern& other)
{
    (void)other;
}

Intern& Intern::operator=(const Intern& other)
{
    (void)other;
    return (*this);
}

Intern::~Intern()
{
}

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

struct FormEntry
{
    const char* name;
    AForm* (*create)(const std::string&);
};

static const FormEntry g_forms[3] =
{
    { "shrubbery creation", &createShrubbery },
    { "robotomy request", &createRobotomy },
    { "presidential pardon", &createPardon }
};

AForm* Intern::makeForm(const std::string& formName, const std::string& target) const
{
    for (int i = 0; i < 3; i++)
    {
        if (formName == g_forms[i].name)
        {
            std::cout << "Intern creates " << formName << std::endl;
            return g_forms[i].create(target);
        }
    }
    std::cout << "Intern cannot create \"" << formName << "\": unknown form name" << std::endl;
    return NULL;
}