#include <string>
#include <iostream>
#include <cmath>
#include <climits>
#include <vector>

#include "Token.h"
#include "MyException.h"
#include "Token_Stream.h"
#include "Variable.h"
#include "Function.h"

/*
 * Простой калькулятор
 * 
 * История версий:
 * 
 * Хромеев Д. С. Разработка первой версии программы                                                                    23.11.2026
 * Хромеев Д. С. Добавил возможность объявления и использования переменных и использования функции sqrt                02.12.2026
 * Хромеев Д. С. Реализация оператора присваивания переменной после объяления переменной + наведение порядка в коде    14.12.2026
 * 
 * Эта программа реализует основные выражения калькулятора.
 * Ввод из потока cin; вывод в поток cout.
 * 
 * Грамматика для ввода:
 * 
 * Инструкция:
 *     Выражение
 *     Печать
 *     Выход
 *     Инструкция вычисления
 *     
 * Печать:
 *     ;
 * 
 * Выход:
 *     q
 * 
 * Выражение:
 *     Терм
 *     Выражение + Терм
 *     Выражение - Терм
 * 
 * Терм:
 *     Первичное выражение
 *     Терм * Первичное выражение
 *     Терм / Первичное выражение
 *     Терм % Первичное выражение
 *     Первичное выражение = Выражение
 *     !Терм
 *     
 * Первичное выражение:
 *     Число
 *     Переменная
 *     Вызов_функции
 *     ( Выражение )
 *     - Первичное выражение
 *     + Первичное выражение
 *     
 * Вызов_функции
 *     Имя_функции ( Параметры )
 *     
 * Параметры
 *     Параметр
 *     Параметр , Параметры
 *     
 * Параметр
 *     Выражение
 *     
 * Переменная
 *     Имя
 *     
 * Объявление
 *     let Переменная = Выражение
 *     # Переменная = Выражение
 *     const Константа = Выражение
 *     
 *     
 * Присваивание
 *     Переменная = Выражение
 *     
 * Число:
 *     литерал_с_плавающей_точкой
 *     
 * Ввод из потока cin через поток Token_stream с именем ts
*/

//константы для предопределённых имён:
#define PI 3.1415926535
#define E 2.7182818284
#define k 1000

using namespace std;

Token_Stream ts;

const string prompt = "> "s; // Приглашение ко вводу
const string result = "= "s; // Используется для указания на то, что далее следует результат

vector<Variable> var_table;

double get_value(string s) // возвращает значение переменной с именем s
{
    for(int i = 0; i < var_table.size(); ++i)
    {
        if(var_table[i].name == s)
            return var_table[i].value;
    }
    throw CMyException("get: неопределённая переменная " + s);
}

double set_value(string s, double d) // присваивает объекту класса Variable с именем s значение d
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

bool is_declared(string var) // есть ли переменная var в векторе var_table?
{
    for(int i = 0; i < var_table.size(); ++i)
    {
        if(var_table[i].name == var)
            return true;
    }
    
    return false;
}

double define_name(string var, double val, bool isConst) // добавляем пару (var, val) в вектор var_table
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

void clean_up_mess() // очистить сообщения
{
    ts.ignore(print);
}

double factorial(double left) // вычислить факториал числа (применимо только для целого числа, иначе будет ошибка)
{
    if(left < INT_MAX && left >= 0.0)
    {
        if(left == 0.0 || left == 1.0)
            return 1.0;
        if(left == 2.0)
            return 2.0;
        
        int i = static_cast<int>(left);
        
        if(!std::isnan(i) && !std::isinf(i) && i == left)
        {
            while(i > 2)
                left *= --i;
        }
        else
            throw CMyException("Факториал не применим!");
    }
    else
        throw CMyException("Факториал не применим!");
    
    return left;
}

Token primary();
double expression();

// присваивание
double assignment(Token t)
{
    if(t.kind != name)
        throw CMyException("Неверное присваивание"s);
    
    double d = expression();
    return set_value(t.name, d);
}

// Терм (операторы *, /, %, !, =)
double term()
{
    Token t1 = primary();
    double left = t1.value;
    Token t = ts.get();
    
    while(true)
    {
        switch (t.kind)
        {
        case '*':
        {
            Token t2 = primary();
            left *= t2.value;
        }
        break;
        case '/':
        {
            Token t2 = primary();
            double d = t2.value;
            if(d == 0)
                throw CMyException("Деление на нуль"s);
            
            left /= d;
            break;
        }
        case '%':
        {
            Token t2 = primary();
            double d = t2.value;
            int i1 = int(left);
            if(i1 != left)
                throw CMyException("Левый операнд % не целое число"s);
            int i2 = int(d);
            if(i2 != d)
                throw CMyException("Правый операнд % не целое число"s);
            if(i2 == 0)
                throw CMyException("%: деление на нуль"s);
            left = i1 % i2;
            t = ts.get();
            break;
        }
        case '=':
            return assignment(t1);
        default:
            ts.putback(t);
            return left;
        }
        
        t = ts.get();
    }
}

// выражение (операторы + и -)
double expression()
{
    double left = term();
    Token t = ts.get();
    while(true)
    {
        switch(t.kind)
        {
        case '+':
            left += term();
            break;
        case '-':
            left -= term();
            break;
        default:
            ts.putback(t);
            return left;
        }
        t = ts.get();
    }
}

// параметры функции
vector<double> parameters()
{
    vector<double> res;
    Token t = ts.get();
    
    while(t.kind != ')')
    {
        ts.putback(t);
        double d = expression();
        res.push_back(d);
        t = ts.get();
        if(t.kind == ',')
        {
            vector<double> res_tmp = parameters();
            res.insert(res.end(), res_tmp.begin(), res_tmp.end());
            t = ts.get();
        }
    }
    ts.putback(t);
    
    return res;
}

// функция
double function(string name)
{
    Token t = ts.get();
    
    if(t.kind == '(')
    {
        vector<double> par = parameters();
        t = ts.get();
        if(t.kind != ')')
            throw CMyException("Для функции "s + name + " отсутствует закрывающая скобка"s);
        return ExecuteFunction(name, par);
    }
    
    throw CMyException("Для функции "s + name + " не найдена открывающая скобка");
}

// первичное выражение (операторы (), {}, унарные +, -, число и наименование переменной)
Token primary()
{
    Token t = ts.get();
    char ch = t.kind;
    switch(ch)
    {
    case '(':
    case '{':
        {
            double d = expression();
            t = ts.get();
            if(ch == '(' && t.kind != ')')
                throw CMyException("Отсутствует ')'"s);
            if(ch == '{' && t.kind != '}')
                throw CMyException("Отсутствует '}'"s);
            t.value = d;
            return t;
        }
    case number: // number обозначает число
        return t; // возвращаем число
    case '-':
    {
        Token t1 = primary();
        t1.value = -t1.value;
        return t1;
    }
    case '+':
        return primary();
    case name:
        t.value = get_value(t.name);
        return t;
    case '!':
    {
        Token t1 = primary();
        t.value = factorial(t1.value);
        return t;
    }
    case func:
        t.value = function(t.name);
        return t;
    default:
        throw CMyException("Ожидалось первичное выражение: "s + t.name);
    }
}

// объявление и инициализация переменной
double declaration(bool isConst)
// предполагается, что мы можем выделить ключевое слово "let"
// обработка: name = выражение
// объявляется переменная с именем "name" с начальным значением,
// заданным "выражением"
{
    Token t = ts.get();
    if(t.kind != name/*ass*/)
        throw CMyException("в объявлении ожидается переменная name"s);
    
    string var_name = t.name;
    
    Token t2 = ts.get();
    if(t2.kind != '=')
    {
        ts.putback(t2);
        throw CMyException("в объявлении '"s + var_name + "' пропущен символ = "s);
    }
    
    double d = expression();
    define_name(var_name, d, isConst);
    
    return d;
}

// выражение с переменными
double statement()
{
    Token t = ts.get();
    switch(t.kind)
    {
    // ключевое слово объявления переменной
    case let:
        return declaration(false);
    case cnst:
        return declaration(true);
    default:
        ts.putback(t);
        return expression();
    }
}

void calculate() // цикл вычисления выражения
{
    while(cin)
    {
        try
        {
            cout << prompt; // приглашение к вводу
            Token t = ts.get();

            while(t.kind == print)
                t = ts.get();

            if(t.kind == quit)
            {
                char ch;
                cout << "Введите любой символ для выхода: ";
                cin >> ch;
                break;
            }

            ts.putback(t);

            cout << result << statement() << '\n'; // вывод результата
            cin.clear();
            cin.ignore();
        }
        catch(exception& e)
        {
            cerr << e.what() << endl; // выводим сообщение об ошибке
            clean_up_mess();
        }
    }
}

double Sqrt(vector<double> a)
{
    if(a.size() != 1)
        throw CMyException("Функция sqrt принимает один параметр"s);
    if(a[0] < 0)
        throw CMyException("Нельзя извлечь квадратный корень из отрицательного числа"s);
    return sqrt(a[0]);
}

double Pow(vector<double> par)
{
    if(par.size() != 2)
        throw CMyException("Функция pow принимает два параметра"s);
    
    if(par[1] < 0.0)
        throw CMyException("Второй параметр функции pow должен быть неотрицательным целым числом"s);
    
    int p = (int)par[1];
    if(par[1] != p)
        throw CMyException("Второй параметр функции pow должен быть целым числом"s);
    
    double res = par[0];
    for(int i = 0; i < p - 1; ++i)
        res *= par[0];
    
    return res;
}

// экспортируемая функция
int main()
{
    try
    {
        //предопределённые имена:
        define_name("pi"s, PI, true);
        define_name("e"s, E, true);
        define_name("k"s, k, true);
        Function *f1 = AddFunction("sqrt"s, Sqrt);
        f1->AddParam("a");
        
        Function *funcPow = AddFunction("pow"s, Pow);
        funcPow->AddParam("a");
        funcPow->AddParam("p");
        calculate();
    }
    catch(exception& e)
    {
        cerr << e.what() << '\n';
        cout << "Чтобы закрыть окно, введите символ ~\n";
        char ch;
        while(cin >> ch) // продолжает чтение после ввода символа ~
            if(ch == '~') return 0;
        
        return 0;
    }
    catch(...)
    {
        cerr << "Неопределённое исключение\n";
        cout << "Чтобы закрыть окно, введите символ ~\n";
        char ch;
        while(cin >> ch) // продолжает чтение после ввода символа ~
            if(ch == '~') return 0;
    }
}
