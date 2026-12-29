/*
 * 21/12/2026
 * Written by Omurhan Isler
 *
 */

#include "StudentMenu.h"
#include "Student.h"
#include "Department.h"
#include "Course.h"
#include "Enrollment.h"
#include "Assessment.h"
#include "CourseStatus.h"
#include <iomanip>
#include <iostream>

StudentMenu::StudentMenu(Student& student, Department& dept)
    : student(student), dept(dept) {}

std::string StudentMenu::getTitle() const {
    return "Öğrenci Menüsü - " + student.getName() +
           " (Kredi: " + std::to_string(dept.totalCredits(student.getID())) +
           "/" + std::to_string(student.getMaxCredits()) + ")";
}

std::vector<std::string> StudentMenu::getOptions() const {
    return {
        "Tüm Dersleri Listele",
        "Derse Kayıt Ol",
        "Dersten Çık",
        "Derslerim ve Notlarım",
        "Bilgilerimi Göster",
        "Oturumu Kapat"
    };
}

void StudentMenu::handleChoice(int choice) {
    switch (choice) {
        case 0:
            listCourses();
            break;
        case 1:
            enrollCourse();
            break;
        case 2:
            dropCourse();
            break;
        case 3:
            showMyCoursesAndGrades();
            break;
        case 4:
            showMyInfo();
            break;
        case 5:
            stop();
            break;
        default:
            break;
    }
}

void StudentMenu::listCourses() const {
    if (dept.getCourses().empty()) {
        std::cout << "Erişilebilir ders yok." << std::endl;
        return;
    }
    std::cout << "Mevcut Dersler:" << std::endl;
    dept.printCourses();
    std::cout << "\nMevcut Kredi: " << dept.totalCredits(student.getID())
              << "/" << student.getMaxCredits() << std::endl;
}

void StudentMenu::enrollCourse() {
    if (dept.getCourses().empty()) {
        std::cout << "Kayıt olunabilecek ders bulunmamaktadır." << std::endl;
        return;
    }

    listCourses();
    int courseID = readInput<int>("\nKayıt olunacak ders ID (İptal: 0): ");
    if (courseID == 0) {
        skipWait();
        return;
    }

    dept.enroll(&student, courseID);
    Course* course = dept.findCourse(courseID);
    std::cout << course->getID() << " " << course->getName()
              << " dersine başarıyla kayıt olundu." << std::endl;
}

void StudentMenu::dropCourse() {
    std::vector<Course*> myCourses = dept.coursesOfStudent(student.getID());
    if (myCourses.empty()) {
        std::cout << "Kayıtlı olduğunuz ders bulunmamaktadır." << std::endl;
        return;
    }

    std::cout << "Kayıtlı Dersleriniz:" << std::endl;
    for (const Course* c : myCourses) {
        c->printProperties();
    }

    int courseID = readInput<int>("\nBırakılacak ders ID (İptal: 0): ");
    if (courseID == 0) {
        skipWait();
        return;
    }

    dept.drop(student.getID(), courseID);
    std::cout << courseID << " kimlikli dersten başarıyla çıkıldı." << std::endl;
}

void StudentMenu::showMyCoursesAndGrades() const {
    std::vector<Course*> myCourses = dept.coursesOfStudent(student.getID());
    if (myCourses.empty()) {
        std::cout << "Kayıtlı olduğunuz ders bulunmamaktadır." << std::endl;
        return;
    }

    std::cout << "Kayıtlı Dersleriniz ve Notlarınız:\n" << std::endl;

    std::ios_base::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrec = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);

    for (const Course* c : myCourses) {
        std::cout << c->getID() << " - " << c->getName()
                  << " (" << c->getCredits() << " kredi) | Durum: "
                  << toString(c->getStatus()) << "\n";

        const Enrollment& e = c->getEnrollment(student.getID());
        const std::vector<Assessment*>& assessments = c->getAssessments();

        if (assessments.empty()) {
            std::cout << "  Değerlendirme henüz tanımlanmamış.\n";
        } else {
            for (size_t i = 0; i < assessments.size(); ++i) {
                std::cout << "  - " << assessments[i]->getName()
                          << " (%" << assessments[i]->getWeight() << "): "
                          << e.getScore(static_cast<int>(i))
                          << " / " << assessments[i]->getMaxScore() << "\n";
            }
        }

        if (c->getStatus() == CourseStatus::Finalized) {
            std::cout << "  Ortalama: " << e.getAverage()
                      << " | Harf Notu: " << e.getLetterGrade() << "\n";
        } else {
            std::cout << "  Ortalama / Harf Notu: Henüz kesinleşmedi.\n";
        }
        std::cout << "\n";
    }

    std::cout.flags(oldFlags);
    std::cout.precision(oldPrec);

    std::cout << "Toplam Kredi: " << dept.totalCredits(student.getID())
              << "/" << student.getMaxCredits() << std::endl;
}

void StudentMenu::showMyInfo() const {
    std::cout << "Kullanıcı Bilgilerim:\n" << std::endl;
    student.printProperties();
    std::cout << "Mevcut Kredi: " << dept.totalCredits(student.getID())
              << "/" << student.getMaxCredits() << std::endl;
}
