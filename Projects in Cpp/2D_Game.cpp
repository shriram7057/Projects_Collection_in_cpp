/*
Project: 2D Game Engine Core (Console Demo)
Language: C++17
Concepts: game loop, update/render pattern, entities, chrono, threading

Description:
- Small demo engine: init, update, render in console (ASCII)
- Corrected to use delta time (dt) for movement calculation.
- Added a way to identify entities without hard-coded indices.

Compile:
    g++ -std=c++17 game_core.cpp -o game_core -pthread

Run:
    ./game_core
*/

#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <cmath> // For std::fmod (or simply use integer logic as below)
using namespace std;

// --- Entity Structure ---
struct Entity
{
    // Use floating-point for internal position for smooth, speed-based movement
    double x_pos, y_pos; 
    int x, y; // Integer position for rendering
    char c;
    string tag; // A way to identify entities without indices
    double speed; // Movement speed in units per second

    Entity(double x, double y, char ch, const string& t, double s = 0.0) 
        : x_pos(x), y_pos(y), x(static_cast<int>(x)), y(static_cast<int>(y)), c(ch), tag(t), speed(s) {}

    // Method to synchronize integer render position with float position
    void update_render_pos() {
        x = static_cast<int>(round(x_pos));
        y = static_cast<int>(round(y_pos));
    }
};

// --- Engine Class ---
class Engine
{
    bool running = true;
    vector<Entity> entities;
    const int width = 40;
    const int height = 12;

public:
    void init()
    {
        // Entity 0: Player
        entities.emplace_back(5.0, 5.0, '@', "Player", 0.0); 
        // Entity 1: Enemy, moving at 5 units/second
        entities.emplace_back(25.0, 6.0, 'E', "Enemy", 5.0); 
    }

    void update(double dt)
    {
        // Simple behavior: move all entities with a 'tag' of "Enemy" left
        // using delta time (dt) to ensure consistent speed.
        for (auto &e : entities)
        {
            if (e.tag == "Enemy")
            {
                // New position: Current position - (Speed * Delta Time)
                e.x_pos -= e.speed * dt; 

                // Boundary check and wrap-around
                if (e.x_pos < 0) {
                    // Use modulo arithmetic for proper wrap-around when using floating-point
                    // A simple width - 1 adjustment is sufficient for this linear movement
                    e.x_pos += width; 
                }
            }
            // Update the integer position used for rendering
            e.update_render_pos(); 
        }

        // Add an early exit condition, like hitting a tick limit
        static int total_ticks = 0;
        total_ticks++;
        if (total_ticks >= 80) {
            running = false;
        }
    }

    void render()
    {
        // simple clear
#ifdef _WIN32
        system("cls");
#else
        // Use ANSI escape codes for more reliable and faster clearing/cursor reset
        // This is often better than system("clear")
        cout << "\033[2J\033[1;1H"; 
#endif
        
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                char ch = '.';
                for (auto &e : entities)
                    // Check entity's integer render position
                    if (e.x == x && e.y == y) 
                    {
                        ch = e.c;
                        break;
                    }
                cout << ch;
            }
            cout << "\n";
        }
    }

    void run()
    {
        using clock = chrono::high_resolution_clock;
        auto prev = clock::now();
        // Target framerate: 60 FPS -> approx 16.66ms per frame
        // Let's keep your 120ms sleep for a slow demo, but it's not a real game loop.
        const chrono::milliseconds frame_delay(120); 

        cout << "\nStarting game loop...\n";

        while (running)
        {
            auto now = clock::now();
            // Calculate delta time (dt) in seconds
            double dt = chrono::duration<double>(now - prev).count(); 
            prev = now; // Update the previous time point

            // --- Core Loop Logic ---
            update(dt);
            render();
            // --- End Core Loop Logic ---

            // Simple wait logic (not robust, but fine for a demo)
            this_thread::sleep_for(frame_delay); 
        }
        cout << "Engine demo finished.\n";
    }
};

int main()
{
    cout << "=== 2D Game Engine Core Demo ===\n";
    Engine e;
    e.init();
    e.run();
    return 0;
}