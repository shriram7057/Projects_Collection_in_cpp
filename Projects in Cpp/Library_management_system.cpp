/*
README:
# Library Management System
Allows adding, searching, and displaying books using OOP.
*/

#include <iostream>
#include <vector>
using namespace std;

class Book
{
public:
    string title, author;
    int id;
    Book(int i, string t, string a) : id(i), title(t), author(a) {}
};

vector<Book> library;

void addBook()
{
    int id;
    string title, author;
    cout << "Enter ID: ";
    cin >> id;
    cout << "Enter Title: ";
    cin.ignore();
    getline(cin, title);
    cout << "Enter Author: ";
    getline(cin, author);
    library.emplace_back(id, title, author);
}

void showBooks()
{
    for (auto &b : library)
        cout << b.id << " | " << b.title << " by " << b.author << endl;
}

int main()
{
    int ch;
    do
    {
        cout << "\n1.Add Book\n2.View Books\n3.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1)
            addBook();
        else if (ch == 2)
            showBooks();
    } while (ch != 3);
}
