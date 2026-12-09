
#include "ScalarConverter.hpp"


static bool isIntegerLiteral(const std::string& literal)
{
    if (literal.empty())
        return false;

    std::size_t i = 0;

    if (literal[i] == '+' || literal[i] == '-')
        i++;

    if (i == literal.length())
        return false;

    while (i < literal.length())
    {
        if (!std::isdigit(static_cast<unsigned char>(literal[i])))
            return false;
        i++;
    }

    return true;
}

static bool isFloatLiteral(const std::string& literal)
{
    if (literal.empty() || literal[literal.length() - 1] != 'f')
        return false;

    std::size_t i = 0;
    std::size_t dotCount = 0;
    std::size_t digitBeforeDot = 0;
    std::size_t digitAfterDot = 0;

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

    return (dotCount == 1
        && digitBeforeDot > 0
        && digitAfterDot > 0);
}

static bool isDoubleLiteral(const std::string& literal)
{
    if (literal.empty())
        return false;

    std::size_t i = 0;
    std::size_t dotCount = 0;
    std::size_t digitBeforeDot = 0;
    std::size_t digitAfterDot = 0;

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

    return (dotCount == 1
        && digitBeforeDot > 0
        && digitAfterDot > 0);
}

void ScalarConverter::convert(const std::string& literal)
{
    if (literal == "nan" || literal == "+inf" || literal == "-inf")
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;

        if (literal == "nan")
        {
            std::cout << "float: nanf" << std::endl;
            std::cout << "double: nan" << std::endl;
        }
        else if (literal == "+inf")
        {
            std::cout << "float: +inff" << std::endl;
            std::cout << "double: +inf" << std::endl;
        }
        else
        {
            std::cout << "float: -inff" << std::endl;
            std::cout << "double: -inf" << std::endl;
        }
    }
    else if (literal == "nanf" || literal == "+inff" || literal == "-inff")
    {
        std::cout << "char: impossible" << std::endl;
        std::cout << "int: impossible" << std::endl;

        if (literal == "nanf")
        {
            std::cout << "float: nanf" << std::endl;
            std::cout << "double: nan" << std::endl;
        }
        else if (literal == "+inff")
        {
            std::cout << "float: +inff" << std::endl;
            std::cout << "double: +inf" << std::endl;
        }
        else
        {
            std::cout << "float: -inff" << std::endl;
            std::cout << "double: -inf" << std::endl;
        }
    }
    else if (literal.length() == 1
        && !std::isdigit(static_cast<unsigned char>(literal[0]))
        && std::isprint(static_cast<unsigned char>(literal[0])))
    {
        char charValue = literal[0];

        int intValue = static_cast<int>(charValue);
        float floatValue = static_cast<float>(intValue);
        double doubleValue = static_cast<double>(intValue);

        std::cout << "char: '" << charValue << "'" << std::endl;
        std::cout << "int: " << intValue << std::endl;

        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << floatValue << "f" << std::endl;
        std::cout << "double: " << doubleValue << std::endl;
    }
    else if (isIntegerLiteral(literal))
    {
        const char *string = literal.c_str();
        char *end;

        errno = 0;
        long value = std::strtol(string, &end, 10);

        if (errno == ERANGE || *end != '\0')
        {
            std::cout << "Error: invalid or out-of-range number" << std::endl;
            return;
        }

        if (value < INT_MIN || value > INT_MAX)
        {
            std::cout << "Error: value is outside int range" << std::endl;
            return;
        }

        int intValue = static_cast<int>(value);

        if (intValue < std::numeric_limits<char>::min()
            || intValue > std::numeric_limits<char>::max())
        {
            std::cout << "char: impossible" << std::endl;
        }
        else
        {
            char charValue = static_cast<char>(intValue);

            if (std::isprint(static_cast<unsigned char>(charValue)))
                std::cout << "char: '" << charValue << "'" << std::endl;
            else
                std::cout << "char: Non displayable" << std::endl;
        }

        std::cout << "int: " << intValue << std::endl;

        float floatValue = static_cast<float>(intValue);
        double doubleValue = static_cast<double>(intValue);

        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << floatValue << "f" << std::endl;
        std::cout << "double: " << doubleValue << std::endl;
    }
    else if (isFloatLiteral(literal))
    {
        const char *string = literal.c_str();
        char *end;

        errno = 0;
        double value = std::strtod(string, &end);

        if (errno == ERANGE || *end != 'f' || *(end + 1) != '\0')
        {
            std::cout << "Error: invalid or out-of-range number" << std::endl;
            return;
        }

        if (value > std::numeric_limits<float>::max()
            || value < -std::numeric_limits<float>::max())
        {
            std::cout << "Error: float overflow" << std::endl;
            return;
        }

        float floatValue = static_cast<float>(value);

        if (static_cast<double>(floatValue) < INT_MIN
            || static_cast<double>(floatValue) > INT_MAX)
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
        }
        else
        {
            int intValue = static_cast<int>(floatValue);

            if (intValue < std::numeric_limits<char>::min()
                || intValue > std::numeric_limits<char>::max())
            {
                std::cout << "char: impossible" << std::endl;
            }
            else
            {
                char charValue = static_cast<char>(intValue);

                if (std::isprint(static_cast<unsigned char>(charValue)))
                    std::cout << "char: '" << charValue << "'" << std::endl;
                else
                    std::cout << "char: Non displayable" << std::endl;
            }

            std::cout << "int: " << intValue << std::endl;
        }

        double doubleValue = static_cast<double>(floatValue);

        std::cout << std::fixed << std::setprecision(1);
        std::cout << "float: " << floatValue << "f" << std::endl;
        std::cout << "double: " << doubleValue << std::endl;
    }
    else if (isDoubleLiteral(literal))
    {
        const char *string = literal.c_str();
        char *end;

        errno = 0;
        double value = std::strtod(string, &end);

        if (errno == ERANGE || *end != '\0')
        {
            std::cout << "Error: invalid or out-of-range number" << std::endl;
            return;
        }

        if (value < INT_MIN || value > INT_MAX)
        {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
        }
        else
        {
            int intValue = static_cast<int>(value);

            if (intValue < std::numeric_limits<char>::min()
                || intValue > std::numeric_limits<char>::max())
            {
                std::cout << "char: impossible" << std::endl;
            }
            else
            {
                char charValue = static_cast<char>(intValue);

                if (std::isprint(static_cast<unsigned char>(charValue)))
                    std::cout << "char: '" << charValue << "'" << std::endl;
                else
                    std::cout << "char: Non displayable" << std::endl;
            }

            std::cout << "int: " << intValue << std::endl;
        }

        std::cout << std::fixed << std::setprecision(1);

        if (value > std::numeric_limits<float>::max()
            || value < -std::numeric_limits<float>::max())
        {
            std::cout << "float: impossible" << std::endl;
        }
        else
        {
            float floatValue = static_cast<float>(value);
            std::cout << "float: " << floatValue << "f" << std::endl;
        }

        std::cout << "double: " << value << std::endl;
    }
    else
    {
        std::cout << "Unknown literal type" << std::endl;
    }
}
