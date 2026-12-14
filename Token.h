//Token.h

#ifndef TOKEN_H
#define TOKEN_H

#include <string>

// Объевление класса Token, который хранит в себе лексемы выражений
class Token
{
public:
    /* вид лексемы
     * может иметь следующие значения:
     * + - * / ! % =
     * (){}
     * число с плавающей точкой
     * # ('L')
     * exit ('q') - вывод результата и выход из программы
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

//Token get_token();

#endif // TOKEN_H
