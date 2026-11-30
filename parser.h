#pragma once
#include <string>
#include <stack>
#include "element.h"
class Parser
{
public:
    Parser();
    Element *Parse(const std::string &equationStr);

private:
    static int Precedence(char op);
    void ReduceTop(std::stack<Element *> &operands, std::stack<char> &operators);
};