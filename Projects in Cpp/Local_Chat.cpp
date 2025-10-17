/*
README:
# Local Chat Simulation
A simple chat app simulation for two users in the same console.
## Features
- Switch between users
- Chat history displayed after each message
*/

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Message
{
    string sender, text;
};

vector<Message> chat;

void sendMessage(string user)
{
    Message msg;
    msg.sender = user;
    cout << user << ": ";
    cin.ignore();
    getline(cin, msg.text);
    chat.push_back(msg);
}

void showChat()
{
    cout << "\n--- Chat History ---\n";
    for (auto &m : chat)
        cout << m.sender << ": " << m.text << endl;
}

int main()
{
    int choice;
    string user;
    do
    {
        cout << "\n1.Chat as User1\n2.Chat as User2\n3.Show Chat\n4.Exit\nChoice: ";
        cin >> choice;
        if (choice == 1)
            sendMessage("User1");
        else if (choice == 2)
            sendMessage("User2");
        else if (choice == 3)
            showChat();
    } while (choice != 4);
}
