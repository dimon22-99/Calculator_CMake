#ifndef MYEXCEPTION_H
#define MYEXCEPTION_H

#include <exception>
#include <string>

using namespace std;

class CMyException: public exception
{
private:
    string text;
public:
    CMyException(const string& _text)
    {
        text = _text;
    }
    
    virtual const char* what() const throw()
    {
        return text.c_str();
    }
};

#endif // MYEXCEPTION_H
