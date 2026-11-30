#include "Trig_functions.h"
#include <cmath>
#include "exceptions.h"

double Trig_functions::Value() const
{
    double angle = arg->Value();
    switch (func)
    {
    case 's':
        return std::sin(angle);
    case 'c':
        return std::cos(angle);
    case 't':
        return std::tan(angle);
    default:
        throw InvalidOperator("Invalid trig function");
    }
}
double Trig_functions::DoubleValue() const
{
    return Value();
}
int Trig_functions::intValue() const
{
    return static_cast<int>(Value());
}
bool Trig_functions::isDouble() const
{
    return true;
}
void Trig_functions::Print(std::ostream &os) const
{
    const char *name = "";
    switch (func)
    {
    case 's':
        name = "sin";
        break;
    case 'c':
        name = "cos";
        break;
    case 't':
        name = "tan";
        break;
    default:
        break;
    }
    os << name << '(' << *arg << ')';
}
Element *Trig_functions::Clone() const
{
    return new Trig_functions(*this);
}
Trig_functions::~Trig_functions()
{
    delete arg;
}
Trig_functions::Trig_functions(char func, const Element &arg) : func(func), arg(nullptr)
{
    if (func != 's' && func != 'c' && func != 't')
    {
        throw InvalidOperator("Invalid trig function");
    }
    this->arg = arg.Clone();
}
Trig_functions::Trig_functions(const Trig_functions &other) : Element(other), func(other.func), arg(other.arg->Clone())
{
}
Trig_functions &Trig_functions::operator=(Trig_functions other)
{
    std::swap(func, other.func);
    std::swap(arg, other.arg);
    return *this;
}