#pragma once
#include <string>
#include "element.h"
#include <iostream>

class Operation : public Element
{
private:
    Element *leftElem;
    char op;
    Element *rightElem;

public:
    Operation(const std::string &element);
    Operation(const Element &leftElem, char op, const Element &rightElem);
    Operation(const Operation &other);
    Element *Clone() const override;
    Operation &operator=(Operation other);
    double Value() const override;
    double DoubleValue() const override;
    int intValue() const override;
    bool isDouble() const override;
    virtual ~Operation();
    friend std::ostream &operator<<(std::ostream &os, const Operation &o);
    void Print(std::ostream &os) const override;
};