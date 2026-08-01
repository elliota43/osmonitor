//
// Created by elliot on 7/31/26.
//

#ifndef SYSTEM_MONITOR_TERMINAL_H
#define SYSTEM_MONITOR_TERMINAL_H

#include <termios.h>
#include <unistd.h>

class Terminal {
private:
    struct termios originalTermios;

    void enableRawMode();

public:
    Terminal();
    ~Terminal();

    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;
    Terminal(Terminal&&) = delete;
    Terminal& operator=(Terminal&&) = delete;

    char readKey();
    void clearScreen();
    bool hasInput(int timeout_ms);
};


#endif //SYSTEM_MONITOR_TERMINAL_H
