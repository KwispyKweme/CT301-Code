#pragma once
#include "element.h"
#include <iostream>

class Trig_functions : public Element
{
private:
    char func;
    Element *arg;

public:
    Trig_functions(char func, const Element &arg);
    Trig_functions(const Trig_functions &other);
    Trig_functions &operator=(Trig_functions other);
    ~Trig_functions() override;
    Element *Clone() const override;
    double Value() const override;
    double DoubleValue() const override;
    int intValue() const override;
    bool isDouble() const override;
    void Print(std::ostream &os) const override;
};
