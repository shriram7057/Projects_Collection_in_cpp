/*
Project: Interactive HTTP Server Simulation
Language: C++17
Concepts: File I/O, CLI Interaction

Description:
- Simulates serving files over HTTP
- Users input requested file name
- Returns content if exists, else 404

Compile: g++ -std=c++17 http_server.cpp -o httpserver
Run: ./httpserver
*/

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

void handleRequest(const string &path)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cout << "HTTP/1.1 404 Not Found\nContent-Type: text/plain\n\nFile Not Found!\n";
        return;
    }
    cout << "HTTP/1.1 200 OK\nContent-Type: text/html\n\n";
    string line;
    while (getline(file, line))
        cout << line << "\n";
    file.close();
}

int main()
{
    cout << "=== Interactive HTTP Server Simulation ===\n";
    string command;
    do
    {
        cout << "\nEnter GET request (e.g., GET index.html) or EXIT: ";
        getline(cin, command);

        if (command == "EXIT")
            break;

        if (command.rfind("GET ", 0) == 0)
        {
            string file = command.substr(4);
            handleRequest(file);
        }
        else
            cout << "Invalid command! ❌ Use GET <filename>\n";

    } while (true);

    cout << "Server simulation stopped. 👋\n";
    return 0;
}
