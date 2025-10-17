/*
Project: Interactive Memory Allocator (Modern)
Language: C++17
Concepts: Smart Pointers, Vector, CLI Interaction

Description:
- Simulates memory pool allocation and deallocation
- User can allocate/deallocate memory dynamically
- Tracks usage interactively
- Uses modern C++ features: auto, smart pointers, STL

Compile:
    g++ -std=c++17 memory_allocator_modern.cpp -o memalloc
Run:
    ./memalloc
*/

#include <iostream>
#include <vector>
#include <memory>
using namespace std;

#define POOL_SIZE 1024

class SimpleAllocator
{
    unique_ptr<char[]> pool;
    vector<bool> used;

public:
    SimpleAllocator()
    {
        pool = make_unique<char[]>(POOL_SIZE);
        used.resize(POOL_SIZE, false);
    }

    void *allocate(size_t size)
    {
        for (int i = 0; i <= POOL_SIZE - size; i++)
        {
            bool free = true;
            for (int j = 0; j < size; j++)
                if (used[i + j])
                {
                    free = false;
                    break;
                }

            if (free)
            {
                for (int j = 0; j < size; j++)
                    used[i + j] = true;
                return pool.get() + i;
            }
        }
        return nullptr;
    }

    void deallocate(void *ptr, size_t size)
    {
        int index = static_cast<char *>(ptr) - pool.get();
        for (int i = 0; i < size; i++)
            used[index + i] = false;
    }

    void displayUsage()
    {
        cout << "Memory Usage: ";
        for (auto u : used)
            cout << (u ? '#' : '.');
        cout << "\n";
    }
};

int main()
{
    SimpleAllocator allocator;
    cout << "=== Interactive Memory Allocator ===\n";

    int choice;
    do
    {
        cout << "\n1. Allocate Memory\n2. Deallocate Memory\n3. Show Memory Usage\n4. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1)
        {
            int sz;
            cout << "Enter size to allocate: ";
            cin >> sz;
            void *block = allocator.allocate(sz);
            if (block)
                cout << "Allocated " << sz << " bytes ✅\n";
            else
                cout << "Allocation failed! ❌\n";
        }
        else if (choice == 2)
        {
            int addr, sz;
            cout << "Enter start address (index in pool 0-" << POOL_SIZE - 1 << "): ";
            cin >> addr;
            cout << "Enter size to deallocate: ";
            cin >> sz;
            void *block = reinterpret_cast<char *>(allocator.allocate(0)) + addr;
            allocator.deallocate(block, sz);
            cout << "Deallocated " << sz << " bytes ✅\n";
        }
        else if (choice == 3)
        {
            allocator.displayUsage();
        }

    } while (choice != 4);

    cout << "Exiting Memory Allocator. Goodbye! 👋\n";
    return 0;
}
