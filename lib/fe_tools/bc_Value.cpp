#include "bc_Value.h"

BCValue::BCValue(string formula)
{
    expression = formula;
}

// A utility function to check if a given character is operand
bool BCValue::isOperand(char c) { return (c >= '0' && c <= '9'); }

// utility function to find value of and operand
int BCValue::value(char c) {  return (c - '0'); }

bool BCValue::IsX(char ch)
{
    return (ch == 'x' || ch == 'X');
}

bool BCValue::IsY(char ch)
{
    return (ch == 'y' || ch == 'Y');
}

bool BCValue::IsZ(char ch)
{
    return (ch == 'z' || ch == 'Z');
}

double BCValue::evaluate(vector<double> *coords)
{
    string workingExpression = expression;
    std::replace_if(workingExpression.begin(), workingExpression.end(), IsX, to_string(coords->at(0))[0]);
    std::replace_if( workingExpression.begin(), workingExpression.end(), IsY, to_string(coords->at(1))[0]);
    std::replace_if( workingExpression.begin(), workingExpression.end(), IsZ, to_string(coords->at(2))[0]);

    // Base Case: Given expression is empty
    if (workingExpression == to_string('\0'))  return -1;

    // The first character must be an operand, find its value
    int res = value(workingExpression[0]);

    // Traverse the remaining characters in pairs
    for (int i = 1; workingExpression[i]; i += 2)
    {
        // The next character must be an operator, and
        // next to next an operand
        char opr = workingExpression[i], opd = workingExpression[i+1];

        // If next to next character is not an operand
        if (!isOperand(opd))  return -1;

        // Update result according to the operator
        if (opr == '+')       res += value(opd);
        else if (opr == '-')  res -= value(opd);
        else if (opr == '*')  res *= value(opd);
        else if (opr == '/')  res /= value(opd);

        // If not a valid operator
        else                  return -1;
    }
    return res;
}
