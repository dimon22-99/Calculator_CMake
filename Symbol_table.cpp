// Реализация класса Symbol_table

#include "Symbol_table.h"
#include "MyException.h"

double Symbol_table::get(string s) // возвращает значение переменной с именем s
{
    for(int i = 0; i < var_table.size(); ++i)
    {
        if(var_table[i].name == s)
            return var_table[i].value;
    }
    throw CMyException("get: неопределённая переменная " + s);
}

double Symbol_table::set(string s, double d) // присваивает объекту класса Variable с именем s значение d
{
    for(int i = 0; i < var_table.size(); ++i)
    {
        if(var_table[i].name == s)
        {
            if(var_table[i].IsConst())
                throw CMyException("Переопределение значения константы "s + s + " запрещено"s);
            
            var_table[i].value = d;
            return var_table[i].value;
        }
    }
    throw CMyException("set: неопределённая переменная "s + s);
}

bool Symbol_table::is_declared(string var) // есть ли переменная var в векторе var_table?
{
    for(int i = 0; i < var_table.size(); ++i)
    {
        if(var_table[i].name == var)
            return true;
    }
    
    return false;
}

double Symbol_table::define(string var, double val, bool isConst) // добавляем пару (var, val) в вектор var_table
{
    // Проверяем имя переменной на корректность
    if(var[0] >= '0' && var[0] <= '9')
        throw CMyException("Имя переменной на может начинаться с цифры"s);
    
    for(char ch : var)
    {
        char ch1 = 'a';
        char ch2 = 'Z';
        if((ch < '0' || ch > '9') && (ch < 'a' || ch > 'z') && (ch < 'A' || ch > 'Z') && ch != '_')
            throw CMyException("Имя переменной должно содержать только латинские буквы, цифры и символ '_'"s);
    }
    
    //Если переменная с таким именем уже определена, то переопределяем её значение, иначе добавляем новую переменную
    if(!is_declared(var))
        var_table.push_back(Variable(var, val, isConst));
    else
        throw CMyException("Переменная "s + var + " уже была объявлена ранее"s);
    
    return val;
}
