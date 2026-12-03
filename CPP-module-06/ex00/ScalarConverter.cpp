#include "ScalarConverter.hpp"
#include <iostream>

static bool isIntegerLiteral(const std::string& literal)
{
    if (literal.empty())
        return false;

    size_t i = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;
    if (i == literal.length())
        return false;
    while (i < literal.length())
    {
        if (!std::isdigit(static_cast<unsigned char>(literal[i])))       //isdigit() takes unsigned char
            return false;
        i++;
    }

    return true;
}

static bool isFloatLiteral(const std::string& literal)
{
    if (literal.empty() || literal[literal.length() - 1] != 'f')
        return false;

    size_t i = 0;
    size_t dotCount = 0;
    size_t digitBeforeDot = 0;
    size_t digitAfterDot = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;

    while (i < literal.length() - 1)
    {
        if (literal[i] == '.')
            dotCount++;
        else if (!std::isdigit(static_cast<unsigned char>(literal[i])))
            return false;
        else if (dotCount == 0)
            digitBeforeDot++;
        else
            digitAfterDot++;

        i++;
    }

    return (dotCount == 1 && digitBeforeDot > 0 && digitAfterDot > 0);
}

static bool isDoubleLiteral(const std::string& literal)
{
    if (literal.empty())
        return false;

    size_t i = 0;
    size_t dotCount = 0;
    size_t digitBeforeDot = 0;
    size_t digitAfterDot = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;

    while (i < literal.length())
    {
        if (literal[i] == '.')
            dotCount++;
        else if (!std::isdigit(static_cast<unsigned char>(literal[i])))
            return false;
        else if (dotCount == 0)
            digitBeforeDot++;
        else
            digitAfterDot++;

        i++;
    }

    return (dotCount == 1 && digitBeforeDot > 0 && digitAfterDot > 0);
}

void ScalarConverter::convert(const std::string& literal)
{
    if (literal == "nan" || literal == "+inf" || literal == "-inf")
    {
        std::cout << "Special double literal detected" << std::endl;
    }

    else if (literal == "nanf" || literal == "+inff" || literal == "-inff")
    {
        std::cout << "Special float literal detected" << std::endl;
    }

    else if (literal.length() == 1 &&
         !std::isdigit(static_cast<unsigned char>(literal[0])))
    {
        std::cout << "Char literal detected" << std::endl;
    }

    else if (isIntegerLiteral(literal))
    {
        std::cout << "Int literal detected" << std::endl;
    }

    else if (isFloatLiteral(literal))
    {
        std::cout << "Float literal detected" << std::endl;
    }

    else if (isDoubleLiteral(literal))
    {
        std::cout << "Double literal detected" << std::endl;
    }

    else
    {
        std::cout << "Unknown literal type" << std::endl;
    }
}