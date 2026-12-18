// Определение класса Symbol_table

#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <vector>
#include "Variable.h"

using namespace std;

class Symbol_table
{
private:
    vector<Variable> var_table;
public:
    Symbol_table(){}
    
    double get(string s);                                // возвращает значение переменной с именем s
    double set(string s, double d);                      // присваивает объекту класса Variable с именем s значение d
    bool is_declared(string var);                        // есть ли переменная var в векторе var_table?
    double define(string var, double val, bool isConst); // добавляем пару (var, val) в вектор var_table
};

#endif // SYMBOL_TABLE_H
