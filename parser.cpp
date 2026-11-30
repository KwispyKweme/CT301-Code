#include "parser.h"
#include "operation.h"
#include <sstream>
#include "exceptions.h"
#include "Trig_functions.h"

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
void Parser::ReduceTop(std::stack<Element *> &operands, std::stack<char> &operators)
{
    if (operators.empty() || operands.size() < 2)
    {
        throw InvalidEquationStructure("Malformed Equation");
    }
    Element *right = operands.top();
    operands.pop();
    Element *left = operands.top();
    operands.pop();
    char op = operators.top();
    operators.pop();
    Element *result = nullptr;
    try
    {
        result = new Operation(*left, op, *right);
    }
    catch (...)
    {
        delete left;
        delete right;
        throw;
    }
    delete left;
    delete right;
    operands.push(result);
}

Element *Parser::Parse(const std::string &equationStr)
{
    std::stack<Element *> operands;
    std::stack<char> operators;
    try
    {
        std::istringstream ss(equationStr);
        std::string token;
        while (ss >> token)
        {
            if (token == "(")
            {
                operators.push('(');
            }
            else if (token == ")")
            {
                while (!operators.empty() && operators.top() != '(')
                {
                    ReduceTop(operands, operators);
                }
                if (operators.empty())
                {
                    throw InvalidEquationStructure("Unmatched Parentheses");
                }
                operators.pop();
            }
            else if (token.size() == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/' || token[0] == '%'))
            {
                char current = token[0];
                while (!operators.empty() && operators.top() != '(' && (Precedence(operators.top()) >= Precedence(current)))
                {
                    ReduceTop(operands, operators);
                }
                operators.push(current);
            }
            else if (token == "sin")
            {
                operators.push('s');
            }
            else if (token == "cos")
            {
                operators.push('c');
            }
            else if (token == "tan")
            {
                operators.push('t');
            }
            else
            {
                operands.push(new Element(token));
            }
        }
        while (!operators.empty())
        {
            if (operators.top() == '(')
            {
                throw InvalidEquationStructure("Unmatched Parentheses");
            }
            ReduceTop(operands, operators);
        }
        if (operands.size() != 1)
        {
            throw InvalidElement("Malformed Expression");
        }
        return operands.top();
    }
    catch (...)
    {
        while (!operands.empty())
        {
            delete operands.top();
            operands.pop();
        }
        throw;
    }
}