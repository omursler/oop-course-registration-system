/*
 * 21/12/2026
 * Written by Omurhan Isler
 *
 */

#include "MainMenu.h"
#include "Department.h"
#include "User.h"
#include <iostream>

MainMenu::MainMenu(Department& dept) : dept(dept) {}

std::string MainMenu::getTitle() const {
    return dept.getName() + " - Ana Menü";
}

std::vector<std::string> MainMenu::getOptions() const {
    return {
        "Giriş Yap",
        "Dersleri Listele",
        "Çıkış"
    };
}

void MainMenu::handleChoice(int choice) {
    switch (choice) {
        case 0:
            handleLogin();
            break;
        case 1:
            listCourses();
            break;
        case 2:
            stop();
            break;
        default:
            break;
    }
}

void MainMenu::onBack() {}

void MainMenu::handleLogin() {
    std::cout << "Sisteme Giriş\n" << std::endl;
    std::string username = readLine("Kullanıcı adı: ");
    std::string password = readLine("Şifre: ");
    User* user = dept.login(username, password);
    user->showMenu(dept);
    skipWait();
}

void MainMenu::listCourses() const {
    if (dept.getCourses().empty()) {
        std::cout << "Erişilebilir ders yok." << std::endl;
        return;
    }
    std::cout << "Mevcut Dersler:" << std::endl;
    dept.printCourses();
}
