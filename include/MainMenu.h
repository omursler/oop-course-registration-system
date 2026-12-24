/*
 * 21/12/2026
 * Written by Omurhan Isler
 *
 */

#ifndef MAINMENU_H
#define MAINMENU_H

#include "Menu.h"
#include <string>
#include <vector>

class Department;

class MainMenu : public Menu {
private:
    Department& dept;
    void handleLogin();
    void listCourses() const;
protected:
    std::string getTitle() const override;
    std::vector<std::string> getOptions() const override;
    void handleChoice(int choice) override;
    void onBack() override;
public:
    explicit MainMenu(Department& dept);
};

#endif // end MAINMENU_H
