// listener.cpp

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

            // Print the message from the Peer (Client)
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
    cout << "=== Listener Peer (Server) Starting ===\n";
    cout << "Waiting for a connection on port " << PORT << "...\n";

    int listen_fd = -1;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // 1. Create socket file descriptor
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Optional: Allow reuse of the address/port
    int opt = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        perror("setsockopt failed");
        return 1;
    }

    // 2. Prepare the sockaddr_in structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // 3. Bind the socket
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind failed");
        return 1;
    }

    // 4. Listen for connections
    if (listen(listen_fd, 3) < 0)
    {
        perror("Listen failed");
        return 1;
    }

    // 5. Accept a connection (BLOCKING)
    if ((peer_socket_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len)) < 0)
    {
        perror("Accept failed");
        return 1;
    }

    cout << "Connection established! Start typing messages. (Type EXIT to quit)\n";

    // 6. Start the receiver thread
    thread receiver_thread(receive_messages);

    // 7. Main Loop (Sender)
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

    // 8. Cleanup and Join
    if (peer_socket_fd != -1)
        close(peer_socket_fd);
    close(listen_fd);

    if (receiver_thread.joinable())
    {
        // Need to close the socket before joining to unblock the recv call
        shutdown(peer_socket_fd, SHUT_RDWR);
        receiver_thread.join();
    }

    cout << "Chat session ended. 👋\n";
    return 0;
}