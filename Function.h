// Function.h
// Объявление класса обработки функций Function


// Объявление класса функции

#ifndef FUNCTION_H
#define FUNCTION_H

#include <string>
#include <vector>

#include "MyException.h"

typedef double (*FUNC_TYPE)(std::vector<double>);

class Parameter
{
public:
    std::string name;
    
    Parameter(std::string name_): name(name_)
    {
    }
};

class Function
{
private:
    FUNC_TYPE func;
    
public:
    std::string name;
    std::vector<Parameter> parameters;
    
    Function(std::string name_, FUNC_TYPE func_): name(name_), func(func_)
    {
    }
    
    void AddParam(std::string name_);
    
    double Execute(std::vector<double> params);
};

extern std::vector<Function> functions;
Function *AddFunction(std::string name_, FUNC_TYPE func_);
double ExecuteFunction(std::string name, vector<double> parameters);

#endif // FUNCTION_H
