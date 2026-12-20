/*
 * 19/12/2026
 * Written by Omurhan Isler
 *
 */

#include "Menu.h"
#include "Terminal.h"
#include <exception>
#include <string>

Menu::Menu(): running(false), shouldWait(true) {}

void Menu::stop() {
    running = false; 
} 

void Menu::skipWait() {
    shouldWait = false;
}

void Menu::onBack() {
    stop();
}

std::string Menu::readLine(const std::string& prompt) const {
    std::string line;
    std::cout << prompt << std::flush;
    std::getline(std::cin, line);
    return line;    
}


namespace {
    // Counts visible UTF-8 characters so Turkish letters do not shift borders.
    size_t visualLength(const std::string& text) {
        size_t count = 0;
        for (size_t i = 0; i < text.size(); ++i) {
            if ((static_cast<unsigned char>(text[i]) & 0xC0) != 0x80) {
                ++count;
            }
        }
        return count;
    }

    // Repeats a multi-byte UTF-8 string (e.g. box-drawing segment) count times.
    std::string repeatStr(const std::string& unit, size_t count) {
        std::string result;
        result.reserve(unit.size() * count);
        for (size_t i = 0; i < count; ++i) {
            result += unit;
        }
        return result;
    }
}

void Menu::render(const std::string& title, const std::vector<std::string>& options, int selectedIndex) const {
    Terminal::clearScreen();

    const std::string reset = "\033[0m";
    const std::string borderStyle = "\033[36m";
    const std::string titleStyle = "\033[1;36m";
    const std::string selectedStyle = "\033[1;7m";
    const std::string hintStyle = "\033[2m";

    const std::string hLine = "─";
    const std::string vBar = borderStyle + "│" + reset;
    const std::string hint = "[↑/↓] Gezin  •  [Enter] Seç  •  [←] Geri";

    size_t contentWidth = 44;
    if (visualLength(title) > contentWidth) {
        contentWidth = visualLength(title);
    }
    if (visualLength(hint) > contentWidth) {
        contentWidth = visualLength(hint);
    }
    for (size_t i = 0; i < options.size(); ++i) {
        size_t optionWidth = visualLength(options[i]) + 2; // "▸ " or "  "
        if (optionWidth > contentWidth) {
            contentWidth = optionWidth;
        }
    }

    const size_t innerWidth = contentWidth + 4; // 2 spaces padding on each side
    const std::string horizontal = repeatStr(hLine, innerWidth);
    const std::string topBorder = borderStyle + "╭" + horizontal + "╮" + reset;
    const std::string midBorder = borderStyle + "├" + horizontal + "┤" + reset;
    const std::string botBorder = borderStyle + "╰" + horizontal + "╯" + reset;
    const std::string emptyRow = vBar + std::string(innerWidth, ' ') + vBar;

    const size_t titleLen = visualLength(title);
    const size_t titleLeftPad = (innerWidth - titleLen) / 2;
    const size_t titleRightPad = innerWidth - titleLen - titleLeftPad;

    std::cout << topBorder << "\n";
    std::cout << vBar << std::string(titleLeftPad, ' ')
              << titleStyle << title << reset
              << std::string(titleRightPad, ' ') << vBar << "\n";
    std::cout << midBorder << "\n";
    std::cout << emptyRow << "\n";

    for (size_t i = 0; i < options.size(); ++i) {
        const bool isSelected = (static_cast<int>(i) == selectedIndex);
        const std::string line = (isSelected ? "▸ " : "  ") + options[i];
        const size_t rightPad = contentWidth - visualLength(line);

        if (isSelected) {
            std::cout << vBar << " " << selectedStyle << " " << line
                      << std::string(rightPad, ' ') << " " << reset << " " << vBar << "\n";
        } else {
            std::cout << vBar << "  " << line << std::string(rightPad, ' ') << "  " << vBar << "\n";
        }
    }

    std::cout << emptyRow << "\n";
    std::cout << midBorder << "\n";

    const size_t hintLen = visualLength(hint);
    const size_t hintLeftPad = (innerWidth - hintLen) / 2;
    const size_t hintRightPad = innerWidth - hintLen - hintLeftPad;

    std::cout << vBar << std::string(hintLeftPad, ' ')
              << hintStyle << hint << reset
              << std::string(hintRightPad, ' ') << vBar << "\n";
    std::cout << botBorder << "\n";
    std::cout.flush();
}

int Menu::selectOption(const std::string& title, const std::vector<std::string>& options) const {
    int selected = 0;
    while(true) {
        render(title, options, selected);
        Key key = Terminal::readKey();
        switch (key) {
            case Key::Up:
                if (selected > 0) selected--;
                break;
            case Key::Down:
                if (selected + 1 < static_cast<int>(options.size())) selected++;
                break;
            case Key::Enter:
                return selected;
            case Key::Left:
                return -1;
            default: 
                break;
        }
    }
}

void Menu::run() {
    running = true;

    while (running) {
        std::string title = getTitle();
        std::vector<std::string> options = getOptions();
        if (options.empty()) {
            stop();
            break;
        }
        int choice = selectOption(title, options);
        if (choice == -1) {
            onBack();
            continue;
        }
        Terminal::clearScreen();
        shouldWait = true;
        try {
        handleChoice(choice);
        } catch (const std::exception& e) {
            shouldWait = true;
            std::cout << "\033[1;31m[ERROR] " << e.what() << "\033[0m" << std::endl;
        }
        if (running && shouldWait) {
            Terminal::waitForKey();
        }
    }
}

