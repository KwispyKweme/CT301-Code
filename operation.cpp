#include "operation.h"
#include "exceptions.h"
#include <string>
#include <sstream>

Operation::Operation(const std::string &element)
{
    std::istringstream iss(element);
    std::string leftToken;
    std::string opToken;
    std::string rightToken;
    std::string extraToken;
    if (!(iss >> leftToken >> opToken >> rightToken))
    {
        throw InvalidElement("Expected 3 elements");
    }
    if (iss >> extraToken)
    {
        throw InvalidElement("Too many tokens!");
    }
    if ((opToken.size() != 1) || (opToken[0] != '+' && opToken[0] != '-' && opToken[0] != '/' && opToken[0] != '%' && opToken[0] != '*'))
    {
        throw InvalidOperator("Invalid operator");
    }
}

Operation::Operation(const Element &leftElem, char op, const Element &rightElem) : leftElem(nullptr), op(op), rightElem(nullptr)
{
    if (op != '+' && op != '-' && op != '*' && op != '/' && op != '%')
    {
        throw InvalidOperator("Invalid Mathematical Operator");
    }
    this->leftElem = leftElem.Clone();
    this->rightElem = rightElem.Clone();
}

Element *Operation::Clone() const
{
    return new Operation(*this);
}
double Operation::Value() const
{
    if (leftElem->isDouble() || rightElem->isDouble())
    {
        double left = leftElem->DoubleValue();
        double right = rightElem->DoubleValue();
        switch (op)
        {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            if (right == 0)
            {
                throw DivideByZeroError("Cannot divide by Zero");
            }
            return left / right;
        case '%':
            throw ModuloByDoubleError("Cannot use Modulo on Floating-Point values");
        default:
            throw InvalidOperator("Invalid Mathematical Operator");
        }
    }
    else
    {
        int left = leftElem->intValue();
        int right = rightElem->intValue();
        switch (op)
        {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            if (right == 0)
            {
                throw DivideByZeroError("Can't divide by Zero");
            }
            return left / right;
        case '%':
            if (right == 0)
            {
                throw DivideByZeroError("Cannot do Modulo by Zero");
            }
            return left % right;
        default:
            throw InvalidOperator("Invalid Mathematical Operator");
        }
    }
}
bool Operation::isDouble() const
{
    return leftElem->isDouble() || rightElem->isDouble();
}
int Operation::intValue() const
{
    int left = leftElem->intValue();
    int right = rightElem->intValue();
    switch (op)
    {
    case '+':
        return left + right;
    case '-':
        return left - right;
    case '*':
        return left * right;
    case '/':
        if (right == 0)
        {
            throw DivideByZeroError("Can't divide by Zero");
        }
        return left / right;
    case '%':
        if (right == 0)
        {
            throw DivideByZeroError("Cannot do Modulo by Zero");
        }
        return left % right;
    default:
        throw InvalidOperator("Invalid Mathematical Operator");
    }
}

Operation::~Operation()
{
    delete leftElem;
    delete rightElem;
}
Operation::Operation(const Operation &other) : Element(other), leftElem(nullptr), op(other.op), rightElem(nullptr)
{
    leftElem = other.leftElem->Clone();
    rightElem = other.rightElem->Clone();
}
std::ostream &operator<<(std::ostream &os, const Operation &o)
{
    o.Print(os);
    return os;
}
void Operation::Print(std::ostream &os) const
{
    os << "(" << *leftElem << ' ' << op << ' ' << *rightElem << ")";
}
double Operation::DoubleValue() const
{
    double left = leftElem->DoubleValue();
    double right = rightElem->DoubleValue();
    switch (op)
    {
    case '+':
        return left + right;
    case '-':
        return left - right;
    case '*':
        return left * right;
    case '/':
        if (right == 0)
        {
            throw DivideByZeroError("Cannot divide by Zero");
        }
        return left / right;
    case '%':
        throw ModuloByDoubleError("Cannot use Modulo on Floating-Point values");
    default:
        throw InvalidOperator("Invalid Mathematical Operator");
    }
}
