// Token_Stream.h

#ifndef TOKEN_STREAM_H
#define TOKEN_STREAM_H

#include "Token.h"

const char let = 'L';
const char name = 'a';
const char func = 'F';
const string declkey = "#"s;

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
