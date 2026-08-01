#include "Terminal.h"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    try {
        Terminal term;
        term.clearScreen();

        const int REFRESH_RATE_MS = 1000;
        auto last_update = std::chrono::steady_clock::now();

        bool needs_redraw{true};
        bool running{true};

        while (running) {
           auto now = std::chrono::steady_clock::now();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - last_update).count();

            if (elapsed >= REFRESH_RATE_MS || needs_redraw) {
                term.clearScreen();
                std::cout << "CPU: 12% | RAM: 4GB/16GB (Updated every second)\r\n";
                std::cout << "Press 'q' to quit, 'a' to sort...\r\n";

                last_update = std::chrono::steady_clock::now();
                needs_redraw = false;
                elapsed = 0;
            }

            int time_to_sleep = REFRESH_RATE_MS - elapsed;
            if (time_to_sleep < 0) time_to_sleep = 0;

            if (term.hasInput(time_to_sleep)) {
                char c = term.readKey();

                if (c == 'q') {
                    running = false;
                } else if (c == 'a') {
                    needs_redraw = true;
                }
            }
        }
    } catch (const std::system_error& e) {
        std::cerr << "\r\nTerminal Error: " << e.what() << "\r\n";
        return 1;
    }
}