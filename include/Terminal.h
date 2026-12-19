/*
 * 19/12/2026
 * Written by Omurhan Isler.
 * 
 */
#ifndef TERMINAL_H
#define TERMINAL_H

#include <string>

enum class Key{
    Up,
    Down,
    Left,
    Enter,
    Other
};

class Terminal {
public:
    static Key readKey();
    static void clearScreen();
    static void waitForKey(const std::string& prompt = "Press any key to continue...");
};

#endif //end TERMINAL_H
