#ifndef Trig_functions_h
#include "element.h"
#define Trig_functions_h

class Trig_functions : public Element
{
public:
    double sine(double angle);
    double cosine(double angle);
    double tangent(double angle);
};
#endif