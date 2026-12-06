// Function.cpp
// Реализация класса обработки функций Function

#include <algorithm>
#include "Function.h"

vector<Function> functions;

// Привести строку к нижнему регистру
std::string lower(std::string str)
{
    std::transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return std::tolower(c); });
    return str;
}

void Function::AddParam(std::string name_)
{
    parameters.push_back(Parameter(name_));
}

double Function::Execute(std::vector<double> params)
{
    return func(params);
}

Function *AddFunction(std::string name_, FUNC_TYPE func_)
{
    // Проверяем имя функции на корректность
    if(name_[0] >= '0' && name_[0] <= '9')
        throw CMyException("Имя функции на может начинаться с цифры"s);
    
    for(char ch : name_)
    {
        if((ch < '0' || ch > '9') && (ch < 'a' || ch > 'z') && (ch < 'A' || ch > 'Z') && ch != '_')
            throw CMyException("Имя функции должно содержать только латинские буквы, цифры и символ '_'"s);
    }
    
    functions.push_back(Function(name_, func_));
    return &functions[functions.size() - 1];
}

double ExecuteFunction(std::string name, vector<double> parameters)
{
    std::string name_ = lower(name);
    int i = 0;
    int par_sz = parameters.size();
    
    for(Function f : functions)
    {
        if(lower(f.name) == name_ && f.parameters.size() == par_sz)
            ++i;
        if(i > 1)
            throw CMyException("Переопределение функции "s + name + " с количеством параметров, равным "s + std::to_string(par_sz));
    }
    
    for(Function f : functions)
    {
        if(lower(f.name) == name_ && par_sz == f.parameters.size())
            return f.Execute(parameters);
    }
    throw CMyException("Не найдена функция "s + name + " с количеством параметров "s + std::to_string(par_sz));
}
