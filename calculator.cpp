#include <iostream>
#include <cstring>
#include <cctype>
#include <string>
#include <fstream>
#include <sstream>
#include "element.h"
#include "operation.h"
#include "exceptions.h"
#include "parser.h"
#include <unistd.h>
int Do_Math(const std::string &equation)
{
    Parser parser;
    Element *result = nullptr;
    try
    {
        result = parser.Parse(equation);
        double value = result->Value();
        std::cout << *result << " = " << value << std::endl;
        delete result;
        return 0;
    }
    catch (InvalidElement &e)
    {
        delete result;
        std::cerr << e.what() << std::endl;
        return 3;
    }
    catch (InvalidOperator &e)
    {
        delete result;
        std::cerr << e.what() << std::endl;
        return 4;
    }
    catch (DivideByZeroError &e)
    {
        delete result;
        std::cerr << e.what() << std::endl;
        return 5;
    }
    catch (ModuloByDoubleError &e)
    {
        delete result;
        std::cerr << e.what() << std::endl;
        return 5;
    }
    catch (InvalidEquationStructure &e)
    {
        delete result;
        std::cerr << e.what() << std::endl;
    }
}

int FileMode(std::string File_Path)
{
    std::ifstream file(File_Path);
    if (!file.is_open())
    {
        std::cerr << "File could not be opened" << std::endl;
        return 2;
    }
    std::string line;
    int line_num = 0;
    while (std::getline(file, line))
    {
        ++line_num;
        if (line.find_first_not_of(" \t\r\n\v\f") == std::string::npos)
        {
            continue;
        }
        int code = Do_Math(line);
        if (code != 0)
        {
            std::cerr << "Error on line " << line_num <, std::endl;
            return code;
        }
    }
    return 0;
}
int main(int argc, char *argv[])
{
    if (argc == 1)
    {
        std::cerr << "Usage: Enter either a filename to parse or an equation to be parsed in the format of \"Left_Element Operator Right_Element\"" << std::endl;
        return 1;
    }
    else if (argc == 2)
    {
        FileMode(argv[1]);
    }
    else if (argc == 4) // Note, change this into a function when you get time
    {
        std::string left = argv[1];
        std::string op = argv[2];
        std::string right = argv[3];
        for (size_t i = 0; i < left.length(); ++i)
        {
            if (!std::isdigit(left[i]) && left[i] != '.')
            {
                std::cerr << "Left element contains a non-digit element" << std::endl;
                return 3;
            }
        }
        for (size_t i = 0; i < right.length(); ++i)
        {
            if (!std::isdigit(right[i]) && right[i] != '.')
            {
                std::cerr << "Right element contains a non-digit element" << std::endl;
                return 3;
            }
        }
        if ((op == "/" || op == "%") && stod(right) == 0)
        {
            std::cerr << "Division or Modulo by zero is not allowed" << std::endl;
            return 5;
        }
        if (op != "+" && op != "-" && op != "/" && op != "%" && op != "*")
        {
            std::cerr << "Invalid Mathematical Operator" << std::endl;
            return 4;
        }
        if ((op == "%") && ((left.find('.') != std::string::npos || right.find('.') != std::string::npos)))
        {
            std::cerr << "Modulo is not allowed between floating point values" << std::endl;
            return 5;
        }
        Do_Math(left, op[0], right);
    }
    else
    {
        std::cerr << "Invalid number of arguments" << std::endl;
        return 2;
    }
}
