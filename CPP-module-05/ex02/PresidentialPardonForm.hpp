#ifndef PRESIDENTIAL_PARDON_FORM
# define PRESIDENTIAL_PARDON_FORM

#include <string>

#include "AForm.hpp"

class PresidentialPardonForm: public AForm
{
private:
    std::string target;
    void action() const;

public:
    PresidentialPardonForm();
    PresidentialPardonForm(const std::string& targetName);
    PresidentialPardonForm(const PresidentialPardonForm& other);
    PresidentialPardonForm& operator=(const PresidentialPardonForm& other);
    ~PresidentialPardonForm();
};

#endif