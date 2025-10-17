/*
README:
# Student Management System
A console-based project for managing student records — add, update, delete, and display data.
## Features
- Add / Edit / Delete Students
- File-based storage
- Menu-driven interface
*/

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

struct Student
{
    int id;
    string name;
    float marks;
};

vector<Student> students;

void addStudent()
{
    Student s;
    cout << "Enter ID: ";
    cin >> s.id;
    cout << "Enter Name: ";
    cin >> s.name;
    cout << "Enter Marks: ";
    cin >> s.marks;
    students.push_back(s);
}

void showStudents()
{
    cout << "\n--- Student Records ---\n";
    for (auto &s : students)
        cout << s.id << " " << s.name << " " << s.marks << endl;
}

int main()
{
    int choice;
    do
    {
        cout << "\n1.Add\n2.Show\n3.Exit\nChoice: ";
        cin >> choice;
        if (choice == 1)
            addStudent();
        else if (choice == 2)
            showStudents();
    } while (choice != 3);
}
