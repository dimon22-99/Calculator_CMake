// Token_Stream.h
// реализация класса Token_Stream

#include <iostream>

#include "MyException.h"
#include "Token_Stream.h"

using namespace std;

// создаёт поток Token_Stream, считывающий данные из cin
Token_Stream::Token_Stream():full(false), buffer(0)
{
}

// возвращает лексему в поток
void Token_Stream::putback(Token t)
{
    if(full)
        throw CMyException("putback() в полный буфер"s);
    buffer = t;
    full = true;
}

// считывает лексему
Token Token_Stream::get()
{
    if(full) // проверяем, есть ли в потоке хотя бы одна лексема
    {
        full = false;
        return buffer;
    }
    
    char ch;
    //cin >> ch; // Перевод: "оператор >> игнорирует разделители: пробелы, переход на новую строку, табуляцию и пр."
    ch = cin.get();
    while(isspace(ch) && ch != '\n')
        ch = cin.get();
    
    switch(ch)
    {
    case '\n':
        return Token(print);
    case help:
    case HLP:
        return Token(help);
    //case print:
    //case quit:
    case '(':
    case ')':
    case '{':
    case '}':
    case '+':
    case '-':
    case '*':
    case '/':
    case '!':
    case '%':
    case '=':
    case ',':
        return Token(ch); // пусть каждый символ обозначает сам себя
    case '.': // литерал с плавающей точкой может начинаться с точки
    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9': // числовой литерал
    {
        cin.putback(ch); // возвращаем цифру обратно во входной поток
        double val;
        cin >> val; // считать число с плавающей точкой
        return Token(number, val);
    }
    /**********************************************************/
    case '#':
        return Token(let);
    /**********************************************************/
    default:
        if(isalpha(ch) || ch == '_')
        {
            string s;
            s += ch;
            while(cin.get(ch) && (isalpha(ch) || isdigit(ch) || ch == '_'))
                s += ch;
            
            // обработка ключевых слов:
            /*************************************************************/
            // Задание 12
            if(s == "exit"s)
            {
                cin.putback(ch);
                return Token(quit);
            }
            /*************************************************************/
            
            if(s == declconst)
                return Token(cnst);
            
            if(s == declkey_let)
                return Token(let);
            
            while(isspace(ch) && ch != '\n') // считываем все пробелы после ключевого слова let или названия переменной/функции
                ch = cin.get();
            
            if(ch == '(')
            {
                cin.putback(ch);
                return Token(func, s);
            }
            else
            {
                cin.putback(ch);
                // если имя переменной используется в выражении, то используем вид токена 'a'
                return Token(name, s);
            }
        }
        throw CMyException("Неправильная лексема: "s + ch);
    }
}

// отбрасывает символы, предшествующие символу c включительно
void Token_Stream::ignore(char c) // символ c обозначает разновидность лексем
{
    // сначала проверяем буфер:
    if(full && c == buffer.kind)
    {
        full = false;
        return;
    }
    full = false;
    
    // теперь проверяем входные данные:
    char ch = 0;
    while(cin >> ch)
    {
        if(ch == c)
            return;
    }
}
