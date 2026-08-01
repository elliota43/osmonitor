//
// Created by elliot on 7/31/26.
//

#include "Terminal.h"

#include <system_error>
#include <unistd.h>
#include <iostream>
#include <poll.h>

Terminal::Terminal() {

    if (tcgetattr(STDIN_FILENO, &originalTermios) == -1) {
        throw std::system_error(errno, std::system_category(), "tcgetattr failed");
    }

    enableRawMode();

}

Terminal::~Terminal() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &originalTermios);
}

void Terminal::enableRawMode() {

    struct termios raw = originalTermios;

    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);

    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        throw std::system_error(errno, std::system_category(), "tcsetattr failed");
    }
}

bool Terminal::hasInput(int timeout_ms) {
    struct pollfd pfd;
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;

    if (poll(&pfd, 1, timeout_ms) == -1) {
        throw std::system_error(errno, std::system_category(), "poll failed");
    }

    return (pfd.revents & POLLIN);
}

char Terminal::readKey() {
    char c = '\0';

    if (read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN) {
        throw std::system_error(errno, std::system_category(), "read failed");
    }
    return c;
}

void Terminal::clearScreen() {
    std::cout << "\x1b[2J\x1b[H" << std::flush;
}
