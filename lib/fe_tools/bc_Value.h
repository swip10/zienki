#ifndef _BCValue_H_
#define _BCValue_H_

#include <algorithm>
#include "factory.h"
#include "vector"


class BCValue
{
protected:
    string expression;

    bool isOperand(char c);
    int value(char c);
    static bool IsX(char ch);
    static bool IsY(char ch);
    static bool IsZ(char ch);

public:

    BCValue(string formula);
    virtual ~BCValue() {;}

    double evaluate(vector<double> *coords);
};

#endif
