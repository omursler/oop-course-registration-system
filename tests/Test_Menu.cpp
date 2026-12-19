/*
 * 19/12/2026
 * Written by Omurhan Isler
 * Description: Interactive test program for Menu (including readInput<T>,
 *              readLine, onBack hook, exception handling) and Terminal classes.
 */

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Menu.h"

class DemoSubMenu : public Menu {
protected:
    std::string getTitle() const override {
        return "Alt Menü (Sol Ok ile Geri Dön)";
    }

    std::vector<std::string> getOptions() const override {
        return {
            "Dersleri listele",
            "Sayı + Metin girişi (readInput<int> + readLine)",
            "Ondalıklı not girişi (readInput<double>)",
            "Hata fırlat (merkezi try-catch testi)",
            "Oturumu kapat"
        };
    }

    void handleChoice(int choice) override {
        switch (choice) {
            case 0:
                std::cout << "101 - Nesne Tabanlı Programlama I (4 Kredi)\n";
                std::cout << "102 - Veri Yapıları (4 Kredi)\n";
                break;
            case 1: {
                int courseID = readInput<int>("Ders ID giriniz (harf girip hatayı test edebilirsiniz): ");
                std::string courseName = readLine("Ders adını giriniz (boşluklu): ");
                std::cout << "Okunan ders: " << courseID << " - " << courseName << "\n";
                break;
            }
            case 2: {
                double score = readInput<double>("Not giriniz (örn. 87.5): ");
                std::cout << "Girilen not: " << score << "\n";
                break;
            }
            case 3:
                throw std::runtime_error("Örnek hata: Kredi sınırı aşıldı!");
            case 4:
                stop();
                break;
            default:
                std::cout << "Geçersiz seçim.\n";
                break;
        }
    }
};

class DemoMainMenu : public Menu {
protected:
    std::string getTitle() const override {
        return "Ders Kayıt ve Not Sistemi - Demo Ana Menü";
    }

    std::vector<std::string> getOptions() const override {
        return {
            "Alt menüye geç (Student/Instructor simülasyonu)",
            "Çıkış"
        };
    }

    void onBack() override {
        // Ana menüde Sol Ok kazara programdan çıkmasın diye boş bırakıldı.
    }

    void handleChoice(int choice) override {
        switch (choice) {
            case 0: {
                DemoSubMenu subMenu;
                subMenu.run();
                skipWait();
                break;
            }
            case 1:
                stop();
                break;
            default:
                std::cout << "Geçersiz seçim.\n";
                break;
        }
    }
};

int main() {
    DemoMainMenu mainMenu;
    mainMenu.run();
    std::cout << "Demo menüden çıkıldı.\n";
    return 0;
}
