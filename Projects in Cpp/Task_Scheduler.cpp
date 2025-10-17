/*
Project: Task Scheduler (Thread Pool Simulation) - Final Attempt
Language: C++17
Concepts: Threads, Queue, Condition Variable, Safe I/O Mutex
Fix: Simplified and ultra-reliable worker exit logic.

Compile: g++ -std=c++17 task_scheduler.cpp -o scheduler -pthread
Run: ./scheduler
*/

#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <vector>
#include <chrono>
#include <limits> // Required for numeric_limits

using namespace std;

// --- Shared Resources ---
queue<function<void()>> tasks;
mutex task_mtx;         // Mutex for the 'tasks' queue and 'running' flag
condition_variable cv;
bool running = true;

mutex io_mtx;          // DEDICATED Mutex for ALL console output (cout)

// --- Helper function for safe console output ---
void print_safe(const string& text) {
    lock_guard<mutex> lock(io_mtx);
    // Using '\n' instead of endl, and flushing the buffer manually (if necessary)
    // can sometimes prevent I/O contention, but endl is often safer. Let's stick with the most robust method.
    cout << text << endl; 
}

// --- Worker Thread Function ---
void worker(int id)
{
    function<void()> task;
    
    // Loop forever until the break statement is reached
    while (true) 
    {
        // 1. Lock and Wait for a Task or Exit Signal
        {
            unique_lock<mutex> lock(task_mtx);
            
            // PREDICATE: Wait until the queue has a task OR the system is shutting down.
            cv.wait(lock, []() { 
                return !tasks.empty() || !running; 
            });
            
            // 2. CRUCIAL EXIT CHECK:
            // If we woke up AND the queue is empty AND the system is shutting down, then EXIT.
            // If the queue is NOT empty, we must process the final task(s) first.
            if (!running && tasks.empty()) {
                print_safe("[Worker " + to_string(id) + "] Shutting down gracefully.");
                return; // Exit the thread function cleanly
            }
            
            // 3. Extract the Task (Guaranteed to be available if we reach here)
            task = tasks.front();
            tasks.pop();
        } // Lock is released automatically here. 

        // 4. Execute the Task (Outside the lock)
        print_safe("[Worker " + to_string(id) + "] Executing task...");
        task();
    }
}

// --- Main Program ---
int main()
{
    print_safe("=== Thread Pool Task Scheduler ===");
    int threadCount = 3;
    vector<thread> pool;

    // Start worker threads
    for (int i = 0; i < threadCount; i++) {
        pool.emplace_back(worker, i + 1);
    }

    int task_counter = 0;
    int choice;
    
    do
    {
        // Display menu safely
        {
            lock_guard<mutex> lock(io_mtx);
            cout << "\n----------------------------------------\n";
            cout << "1. Add Task\n2. Exit (Wait for all tasks to finish)\nChoice: " << flush;
        }

        // Input handling
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0; 
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1)
        {
            // Lock the task queue to submit a new task
            {
                lock_guard<mutex> lock(task_mtx);
                int current_id = ++task_counter;
                
                tasks.push([current_id]()
                {
                    this_thread::sleep_for(chrono::milliseconds(800));
                    print_safe("    [Task " + to_string(current_id) + "] finished work.");
                });
                
                print_safe("-> Task " + to_string(current_id) + " submitted.");
            }
            
            // Wake up one waiting worker
            cv.notify_one();
        }
    } while (choice != 2);

    // --- Shutdown Sequence (The most critical part) ---
    print_safe("\nInitiating graceful shutdown...");

    // 1. Set the flag to false AND notify all threads while holding the lock
    {
        lock_guard<mutex> lock(task_mtx);
        running = false;
    } 
    
    // 2. Notify ALL threads to wake up and see the 'running = false' flag
    cv.notify_all();

    // 3. Wait for all threads to finish
    for (auto &t : pool) {
        if (t.joinable()) {
            t.join();
        }
    }
    
    print_safe("Scheduler stopped. All threads joined. 👋");
    return 0;
}