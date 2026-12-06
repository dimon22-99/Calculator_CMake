//Token.h

#ifndef TOKEN_H
#define TOKEN_H

#include <string>

const char number = 8;
const char quit = 'q'; // t.kind==quit значит, что лексема t - код выхода
const char print = ';'; // t.kind==print значит, что лексема t - код печати

// Объевление класса Token, который хранит в себе лексемы выражений
class Token
{
public:
    /* вид лексемы
     * может иметь следующие значения:
     * + - * / ! % =
     * (){}
     * число с плавающей точкой
     * let ('L')
     * quit ('q') - вывод результата и выход из программы
     * print (';') - вывод результата и ввод нового выражения
    */
    char kind;
    double value; // если вид лексемы - 8 (число), то значение, иначе - 0
    std::string name; // если вид лексемы - 'L', то наименование переменной, иначе - пустая строка
    
    // конструкторы
    Token(char ch):kind(ch), value(0) {}
    Token(char ch, double val): kind(ch), value(val) {}
    Token(char ch, std::string n) :kind(ch), name(n) {}
};

Token get_token();

#endif // TOKEN_H
