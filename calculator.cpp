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
        return 6;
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
            std::cerr << "Error on line " << line_num << std::endl;
            return code;
        }
    }
    return 0;
}
int main(int argc, char *argv[])
{
    int opt;
    char mode = 0;
    std::string file;
    while ((opt = getopt(argc, argv, "cf:")) != -1)
    {
        if (opt == '?')
        {
            std::cout << "Please determine which mode you would like to use, -c for calculator/terminal, -f for filemode" << std::endl;
            return 1;
        }
        if (mode != 0)
        {
            std::cerr << "Only one mode flag is allowed" << std::endl;
            return 2;
        }
        mode = static_cast<char>(opt);
        if (opt == 'f')
        {
            file = optarg;
        }
    }
    int remaining_arguments = argc - optind;
    if (mode == 'c')
    {
        if (remaining_arguments != 3)
        {
            std::cerr << "-c requires exactly 3 arguments: ;eft operator right" << std::endl;
            return 1;
        }
        std::string equation = std::string(argv[optind]) + " " + argv[optind + 1] + " " + argv[optind + 2];
        return Do_Math(equation);
    }
    else if (mode == 'f')
    {
        if (remaining_arguments != 0)
        {
            std::cerr << "-f only takes a filename" << std::endl;
            return 1;
        }
        return FileMode(file);
    }
}
