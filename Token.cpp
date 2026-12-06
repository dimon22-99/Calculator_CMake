// Token.cpp
// реализация класса Token

#include <string>
#include <iostream>

#include "Token.h"
#include "MyException.h"

using namespace std;

// вспомогательные функции:

// является ли выражение экспоненциальным
bool IsExp(char c, int i, int len)
{
    return (i > 0 || i < len - 1) && (c == 'e' || c == 'E');
}

// в правильном ли месте находится операция -?
bool IsLegalMinus(char c, char cc, int i)
{
    return c == '-' && (i == 0 || cc == 'e' || cc == 'E');
}

// является ли строка числом с плавающей точкой?
bool IsDouble(const string& str)
{
    const size_t StrSize = str.size();
    if(StrSize == 0)
        return false;
    
    int i = 0;
    int PointCnt = 0;
    for(char c : str)
    {
        if(!std::isdigit(c) && !IsExp(c, i, StrSize) && !(IsLegalMinus(c, str[i - 1], i) && StrSize > 1) && (c != '.' || PointCnt > 0))
            return false;
        if(c == '.')
            ++PointCnt;
        ++i;
    }
    
    return true;
}

// преобразовать строку в число
double ToDouble(const string& str)
{
    if(IsDouble(str))
        return atof(str.c_str());
    
    throw "Неверный формат числа: "s + str;;
}

//является ли строка единичным символом?
bool IsChar(const string& str)
{
    return str.size() == 1;
}

// считать лексему из потока ввода
Token get_token()
{
    string buf;
    Token tk('\0', 0.0);
    
    if(cin >> buf)
    {
        if(IsDouble(buf))
        {
            tk.kind = number;
            tk.value = ToDouble(buf);
        }
        else
        {
            if(IsChar(buf) && buf.size() == 1 && buf.find_first_of("+-*/()") != string::npos)
            {
                tk.kind = *buf.c_str();
                tk.value = 0.0;
            }
            else
            {
                throw CMyException("Неизвестный формат лексемы: "s + buf);
            }
        }
    }
    
    return tk;
}
