/*
README:
# Banking System
Simulates a basic banking system for deposit, withdrawal, and balance inquiry.
*/

#include <iostream>
using namespace std;

class Bank
{
    string name;
    double balance;

public:
    Bank(string n, double b = 0) : name(n), balance(b) {}
    void deposit(double amt) { balance += amt; }
    void withdraw(double amt)
    {
        if (amt <= balance)
            balance -= amt;
        else
            cout << "Insufficient balance\n";
    }
    void show() { cout << "Account Holder: " << name << "\nBalance: " << balance << endl; }
};

int main()
{
    Bank b("Shriram");
    int ch;
    double amt;
    do
    {
        cout << "\n1.Deposit\n2.Withdraw\n3.Show\n4.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1)
        {
            cout << "Amount: ";
            cin >> amt;
            b.deposit(amt);
        }
        else if (ch == 2)
        {
            cout << "Amount: ";
            cin >> amt;
            b.withdraw(amt);
        }
        else if (ch == 3)
            b.show();
    } while (ch != 4);
}
