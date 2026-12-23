// Token_Stream.h

#ifndef TOKEN_STREAM_H
#define TOKEN_STREAM_H

#include "Token.h"

// виды токенов
const char number = 8;
const char quit = 'q';            // t.kind==quit значит, что лексема t - код выхода
const char print = ';';           // t.kind==print значит, что лексема t - код печати
const char let = 'L';             // объявление переменной
const char name = 'a';            // имя переменной в выражении (например, name + expression)
const char func = 'F';            // имя функции в выражении
const char cnst = 'c';            // объявление константы
const char help = 'h';            // вызов справки
const char HLP  = 'H';            // вызов справки
const std::string declkey = "#"s; // объявление переменной
const std::string declkey_let = "let"s; // объявление переменной
const std::string declconst = "const"s;// объявление константы

// Объявление класса Token_Stream, который помогает считавать лексемы выражений из входного потока
class Token_Stream
{
public:
    Token_Stream(); // создаёт поток Token_Stream, считывающий данные из cin
    
    Token get(); // считывает лексему
    void putback(Token t); // возвращает лексему
    void ignore(char c); // отбрасывает символы, предшествующие символу c включительно
    
private:
    bool full; // есть лексема в буфере?
    Token buffer; // здесь хранится лексема, которая возвращается назад с помощью функции putback()
};

#endif // TOKEN_STREAM_H
