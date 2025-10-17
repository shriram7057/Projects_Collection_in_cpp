/*
README:
# To-Do List App
A simple task manager using vector for dynamic storage.
*/

#include <iostream>
#include <vector>
using namespace std;

vector<string> tasks;

void addTask()
{
    string task;
    cout << "Enter task: ";
    cin.ignore();
    getline(cin, task);
    tasks.push_back(task);
}

void showTasks()
{
    cout << "\nTasks:\n";
    for (int i = 0; i < tasks.size(); ++i)
        cout << i + 1 << ". " << tasks[i] << endl;
}

int main()
{
    int ch;
    do
    {
        cout << "\n1.Add Task\n2.View Tasks\n3.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1)
            addTask();
        else if (ch == 2)
            showTasks();
    } while (ch != 3);
}
