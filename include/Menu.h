/*
 * 19/12/2026
 * Written by Omurhan Isler
 *
 */
#ifndef MENU_H
#define MENU_H 

#include <ios>
#include <string>
#include <vector>
#include <iostream>
#include <limits>

class Menu {
// Attributes
private:
    bool running;
    bool shouldWait;
// Methods
private:
    void render(const std::string& title, const std::vector<std::string>& options, int selectedIndex) const;
    int selectOption(const std::string& title, const std::vector<std::string>& options) const;
protected: 
    void stop();
    void skipWait();
    virtual void onBack();
    template <typename T> T readInput(const std::string& prompt) const;
    std::string readLine(const std::string& prompt) const;
    virtual std::string getTitle() const = 0;
    virtual std::vector<std::string> getOptions() const = 0;
    virtual void handleChoice(int choice) = 0;
public:
    Menu();
    virtual ~Menu() = default;
    void run();
};

template <typename T>
T Menu::readInput(const std::string& prompt) const {
    T value{};
    while (true) {
        std::cout << prompt << std::flush;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\033[1;31m[ERROR] Geçersiz giriş, lütfen tekrar deneyiniz.\033[0m\n";
        }
    }
    return value;
}

#endif // end MENU_H
