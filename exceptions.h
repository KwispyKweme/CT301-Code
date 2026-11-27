#pragma once
#include <stdexcept>
#include <string>

class InvalidElement : public std::invalid_argument
{
public:
    InvalidElement(const std::string &message) : std::invalid_argument(message) {}
};
class InvalidOperator : public std::invalid_argument
{
public:
    InvalidOperator(const std::string &message) : std::invalid_argument(message) {}
};
class DivideByZeroError : public std::domain_error
{
public:
    DivideByZeroError(const std::string &message) : std::domain_error(message) {}
};
class ModuloByZeroError : public std::domain_error
{
public:
    ModuloByZeroError(const std::string &message) : std::domain_error(message) {}
};