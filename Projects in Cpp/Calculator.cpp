/*
README:
# Calculator App
Performs arithmetic operations using function overloading.
*/

#include <iostream>
using namespace std;

class Calculator
{
public:
    double add(double a, double b) { return a + b; }
    double sub(double a, double b) { return a - b; }
    double mul(double a, double b) { return a * b; }
    double div(double a, double b) { return (b != 0) ? a / b : 0; }
};

int main()
{
    Calculator c;
    double a, b;
    char op;
    cout << "Enter expression (e.g. 5 + 3): ";
    cin >> a >> op >> b;

    switch (op)
    {
    case '+':
        cout << "Result: " << c.add(a, b);
        break;
    case '-':
        cout << "Result: " << c.sub(a, b);
        break;
    case '*':
        cout << "Result: " << c.mul(a, b);
        break;
    case '/':
        cout << "Result: " << c.div(a, b);
        break;
    default:
        cout << "Invalid Operator";
    }
}
