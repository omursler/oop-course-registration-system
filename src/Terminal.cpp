/*
 * 19/12/2026
 * Written by Omurhan Isler.
 * Description: Platform-independent terminal input/screen utilities.
 */

#include "Terminal.h"
#include <iostream>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>

    namespace {
        class RawModeGuard {
        private:
            termios originalSettings;

        public:
            RawModeGuard() {
                tcgetattr(STDIN_FILENO, &originalSettings);
                termios raw = originalSettings;
                raw.c_lflag &= ~(ICANON | ECHO);
                raw.c_cc[VMIN] = 1;
                raw.c_cc[VTIME] = 0;
                tcsetattr(STDIN_FILENO, TCSANOW, &raw);
            }

            ~RawModeGuard() {
                tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings);
            }
        };
    }
#endif

Key Terminal::readKey() {
#ifdef _WIN32
    int ch = _getch();
    if (ch  == 13) {
        return Key::Enter;
    } else if (ch == 0 || ch == 224) {
        int code = _getch();
        switch (code) {
            case 72:
                return Key::Up;
            case 75:
                return Key::Left;
            case 80:
                return Key::Down;
            default:
                return Key::Other;
        }
    }
    return Key::Other;
#else
    RawModeGuard guard;
    char ch;
    read(STDIN_FILENO, &ch, 1);
    if (ch == '\r' || ch == '\n') {
        return Key::Enter;
    } else if (ch == '\033') {
        read(STDIN_FILENO, &ch, 1);
        if(ch == '[') {
            read(STDIN_FILENO, &ch, 1);
            switch (ch) {
                case 'A':
                    return Key::Up;
                case 'B':
                    return Key::Down;
                case 'D':
                    return Key::Left;
                default:
                    return Key::Other;
            }
        }
    }
    return Key::Other;
#endif
}

void Terminal::clearScreen() {
    std::cout << "\033[2J\033[H";
    std::cout.flush();    
}

void Terminal::waitForKey(const std::string& prompt) {
    std::cout << prompt << std::endl;
    readKey();
}
