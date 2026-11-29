#include "parser.h"
#include "operation.h"
#include <sstream>

Parser::Parser() {};
int Parser::Precedence(char op)
{
    switch (op)
    {
    case '*':
    case '/':
    case '%':
        return 2;
    case '+':
    case '-':
        return 1;
    default:
        return 0;
    }
}