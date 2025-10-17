// client.cpp

#include <iostream>
#include <thread>
#include <cstring>
#include <string>
#include <atomic>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

using namespace std;

// --- Configuration ---
const int PORT = 8080;
const char *IP_ADDRESS = "127.0.0.1"; // Localhost for simulation
const int BUFFER_SIZE = 1024;
atomic<bool> running(true);

// Global socket descriptor for the connected peer (used by both threads)
int peer_socket_fd = -1;

// --- Receiver Thread Function ---
void receive_messages()
{
    char buffer[BUFFER_SIZE];

    while (running)
    {
        // Clear the buffer before receiving
        memset(buffer, 0, BUFFER_SIZE);

        // Blocking call to receive data from the peer
        int bytes_received = recv(peer_socket_fd, buffer, BUFFER_SIZE - 1, 0);

        if (bytes_received > 0)
        {
            // Null-terminate the received data
            buffer[bytes_received] = '\0';

            // Print the message from the Peer (Listener)
            cout << "\nPeer: " << buffer << "\nYou: " << flush;
        }
        else if (bytes_received == 0)
        {
            // Connection closed by the peer
            cout << "\nPeer disconnected. Type EXIT to quit.\n";
            running = false;
        }
        else
        {
            // An error occurred
            if (running)
            {
                cerr << "\nReceive error.\n";
            }
            running = false;
        }
    }
}

// --- Main Program ---
int main()
{
    cout << "=== Client Peer Starting ===\n";

    struct sockaddr_in server_addr;

    // 1. Create socket file descriptor
    if ((peer_socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // 2. Prepare the sockaddr_in structure for the Listener
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr) <= 0)
    {
        cerr << "Invalid address/ Address not supported \n";
        return 1;
    }

    // 3. Connect to the Listener (BLOCKING)
    cout << "Connecting to " << IP_ADDRESS << ":" << PORT << "...\n";
    if (connect(peer_socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        return 1;
    }

    cout << "Connection established! Start typing messages. (Type EXIT to quit)\n";

    // 4. Start the receiver thread
    thread receiver_thread(receive_messages);

    // 5. Main Loop (Sender)
    string msg;
    while (running)
    {
        cout << "You: " << flush;
        getline(cin, msg);

        if (msg == "EXIT")
        {
            running = false;
            break;
        }

        // Send message to the connected peer
        if (send(peer_socket_fd, msg.c_str(), msg.length(), 0) < 0)
        {
            perror("Send failed");
            running = false;
        }
    }

    // 6. Cleanup and Join
    if (peer_socket_fd != -1)
    {
        // Need to close the socket before joining to unblock the recv call
        shutdown(peer_socket_fd, SHUT_RDWR);
        close(peer_socket_fd);
    }

    if (receiver_thread.joinable())
    {
        receiver_thread.join();
    }

    cout << "Chat session ended. 👋\n";
    return 0;
}