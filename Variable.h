//Variable.h

// Объявление класса Variable, хранящего пары "имя-значение". Требуется для реализации логики переменных в калькуляторе

#ifndef VARIABLE_H
#define VARIABLE_H

#include <string>

using namespace std;

class Variable
{
public:
    string name;
    double value;
    
    Variable(string n, double v, bool IsConst_ = false): name(n), value(v), isConst(IsConst_){}
    bool IsConst()
    {
        return isConst;
    }
    
private:
    bool isConst;
};

#endif // VARIABLE_H
