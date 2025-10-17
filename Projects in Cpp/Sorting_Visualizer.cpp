/*
README:
# Sorting Visualizer
Visualizes sorting algorithms step-by-step in the console.
## Features
- Bubble Sort visualization
- Real-time array updates
*/

#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
using namespace std;

void printArray(vector<int> &arr)
{
    for (int n : arr)
        cout << n << " ";
    cout << endl;
}

void bubbleSort(vector<int> &arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
            printArray(arr);
            this_thread::sleep_for(chrono::milliseconds(400));
        }
    }
}

int main()
{
    vector<int> arr = {7, 4, 5, 2, 9};
    cout << "Original array: ";
    printArray(arr);
    cout << "\nSorting steps:\n";
    bubbleSort(arr);
    cout << "\nSorted array: ";
    printArray(arr);
}
