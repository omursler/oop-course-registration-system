/*
 * 21/12/2026
 * Written by Omurhan Isler
 *
 */

#include "InstructorMenu.h"
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Enrollment.h"
#include "Student.h"
#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "CourseStatus.h"
#include "Exceptions.h"
#include <iostream>

InstructorMenu::InstructorMenu(Instructor& instructor, Department& dept)
    : instructor(instructor), dept(dept) {}

std::string InstructorMenu::getTitle() const {
    return "Öğretim Elemanı Menüsü - " + instructor.getTitle() + " " + instructor.getName();
}

std::vector<std::string> InstructorMenu::getOptions() const {
    return {
        "Derslerimi Listele",
        "Değerlendirme Ekle",
        "Notlandırma Politikasını Değiştir",
        "Notlandırmayı Başlat",
        "Not Gir",
        "Notları Kesinleştir",
        "Not Listesini Görüntüle",
        "Bilgilerimi Göster",
        "Oturumu Kapat"
    };
}

void InstructorMenu::handleChoice(int choice) {
    switch (choice) {
        case 0:
            showMyCourses();
            break;
        case 1:
            addAssessment();
            break;
        case 2:
            changeGradingPolicy();
            break;
        case 3:
            startGrading();
            break;
        case 4:
            enterScore();
            break;
        case 5:
            finalizeGrades();
            break;
        case 6:
            showGradeList();
            break;
        case 7:
            showMyInfo();
            break;
        case 8:
            stop();
            break;
        default:
            break;
    }
}

Course* InstructorMenu::selectOwnCourse() const {
    std::vector<Course*> myCourses = dept.coursesOfInstructor(&instructor);
    if (myCourses.empty()) {
        std::cout << "Sorumlu olduğunuz ders bulunmamaktadır." << std::endl;
        return nullptr;
    }

    std::cout << "Dersleriniz:" << std::endl;
    for (const Course* c : myCourses) {
        c->printProperties();
    }

    int courseID = readInput<int>("\nDers ID seçiniz (İptal: 0): ");
    if (courseID == 0) {
        std::cout << "İşlem iptal edildi." << std::endl;
        return nullptr;
    }

    for (Course* c : myCourses) {
        if (c->getID() == courseID) {
            return c;
        }
    }

    throw NotFoundException(std::to_string(courseID) +
                            " kimlikli ders sorumluluğunuzdaki dersler arasında bulunamadı.");
}

void InstructorMenu::showMyCourses() const {
    std::vector<Course*> myCourses = dept.coursesOfInstructor(&instructor);
    if (myCourses.empty()) {
        std::cout << "Sorumlu olduğunuz ders bulunmamaktadır." << std::endl;
        return;
    }

    std::cout << "Sorumlu Olduğunuz Dersler:" << std::endl;
    for (const Course* c : myCourses) {
        c->printProperties();
        std::cout << "  Toplam Değerlendirme Ağırlığı: %" << c->getTotalWeight() << "\n";
    }
}

void InstructorMenu::addAssessment() {
    Course* course = selectOwnCourse();
    if (course == nullptr) {
        return;
    }

    if (course->getStatus() != CourseStatus::Open) {
        throw CourseRuleException(
            "Değerlendirme ekleme yalnızca Open durumundaki derslerde yapılabilir (mevcut: " +
            toString(course->getStatus()) + ")."
        );
    }

    std::cout << "\nMevcut Değerlendirmeler (Toplam Ağırlık: %"
              << course->getTotalWeight() << "):" << std::endl;
    const std::vector<Assessment*>& assessments = course->getAssessments();
    if (assessments.empty()) {
        std::cout << "  (Henüz değerlendirme yok)" << std::endl;
    } else {
        for (size_t i = 0; i < assessments.size(); ++i) {
            std::cout << "  [" << i << "] " << assessments[i]->getName()
                      << " (Ağırlık: %" << assessments[i]->getWeight()
                      << ", Maks. Puan: " << assessments[i]->getMaxScore() << ")\n";
        }
    }

    std::cout << "\nDeğerlendirme Türü:\n"
              << "  1. Sınav (Exam)\n"
              << "  2. Ödev (Homework)\n"
              << "  3. Proje (Project)\n"
              << "  0. İptal\n";

    int type = readInput<int>("Seçim: ");
    if (type == 0) {
        skipWait();
        return;
    }
    if (type < 1 || type > 3) {
        throw ValidationException("Geçersiz değerlendirme türü seçimi.");
    }

    std::string name = readLine("Değerlendirme adı: ");
    double weight = readInput<double>("Ağırlık (0-100): ");

    Assessment* assessment = nullptr;
    if (type == 1) {
        double minScore = readInput<double>("Minimum geçme notu (0-100, baraj yoksa 0): ");
        assessment = new Exam(name, weight, minScore);
    } else if (type == 2) {
        double maxScore = readInput<double>("Maksimum puan (örn. 100): ");
        assessment = new Homework(name, weight, maxScore);
    } else {
        double bonusLimit = readInput<double>("Bonus puan limiti (bonus yoksa 0): ");
        assessment = new Project(name, weight, bonusLimit);
    }

    course->addAssessment(assessment);
    std::cout << "Değerlendirme başarıyla eklendi. Yeni toplam ağırlık: %"
              << course->getTotalWeight() << std::endl;
}

void InstructorMenu::changeGradingPolicy() {
    Course* course = selectOwnCourse();
    if (course == nullptr) {
        return;
    }

    if (course->getStatus() != CourseStatus::Open) {
        throw CourseRuleException(
            "Notlandırma politikası yalnızca Open durumundaki derslerde değiştirilebilir (mevcut: " +
            toString(course->getStatus()) + ")."
        );
    }

    std::cout << "\nNotlandırma Politikası:\n"
              << "  1. Harf Notu (AA - FF)\n"
              << "  2. Geçti / Kaldı (YT / YZ)\n"
              << "  0. İptal\n";

    int choice = readInput<int>("Seçim: ");
    if (choice == 0) {
        skipWait();
        return;
    }

    GradingPolicy* policy = nullptr;
    if (choice == 1) {
        policy = new LetterGrading();
    } else if (choice == 2) {
        policy = new PassFailGrading();
    } else {
        throw ValidationException("Geçersiz notlandırma politikası seçimi.");
    }

    course->setPolicy(policy);
    std::cout << "Notlandırma politikası başarıyla güncellendi." << std::endl;
}

void InstructorMenu::startGrading() {
    Course* course = selectOwnCourse();
    if (course == nullptr) {
        return;
    }

    course->startGrading();
    std::cout << course->getID() << " " << course->getName()
              << " dersi için notlandırma başlatıldı. Durum: "
              << toString(course->getStatus()) << std::endl;
}

void InstructorMenu::enterScore() {
    Course* course = selectOwnCourse();
    if (course == nullptr) {
        return;
    }

    if (course->getStatus() != CourseStatus::Grading) {
        throw CourseRuleException(
            "Not girişi yalnızca Grading durumundaki derslerde yapılabilir (mevcut: " +
            toString(course->getStatus()) + ")."
        );
    }

    const std::vector<Enrollment>& enrollments = course->getEnrollments();
    if (enrollments.empty()) {
        std::cout << "Bu derste kayıtlı öğrenci bulunmamaktadır." << std::endl;
        return;
    }

    const std::vector<Assessment*>& assessments = course->getAssessments();
    if (assessments.empty()) {
        std::cout << "Bu derste tanımlı değerlendirme bulunmamaktadır." << std::endl;
        return;
    }

    std::cout << "\nKayıtlı Öğrenciler:" << std::endl;
    for (const Enrollment& e : enrollments) {
        std::cout << "  " << e.getStudentID() << " - " << e.getStudent()->getName() << "\n";
    }

    std::cout << "\nDeğerlendirmeler:" << std::endl;
    for (size_t i = 0; i < assessments.size(); ++i) {
        std::cout << "  [" << i << "] " << assessments[i]->getName()
                  << " (Ağırlık: %" << assessments[i]->getWeight()
                  << ", Maks. Puan: " << assessments[i]->getMaxScore() << ")\n";
    }

    int studentID = readInput<int>("\nÖğrenci ID (İptal: 0): ");
    if (studentID == 0) {
        skipWait();
        return;
    }
    int index = readInput<int>("Değerlendirme indeksi: ");
    double score = readInput<double>("Puan: ");

    course->enterScore(studentID, index, score);
    std::cout << "Not başarıyla kaydedildi." << std::endl;
}

void InstructorMenu::finalizeGrades() {
    Course* course = selectOwnCourse();
    if (course == nullptr) {
        return;
    }

    course->finalizeGrades();
    std::cout << "\nNotlar başarıyla kesinleştirildi.\n" << std::endl;
    course->printGradeList();
}

void InstructorMenu::showGradeList() const {
    Course* course = selectOwnCourse();
    if (course == nullptr) {
        return;
    }

    std::cout << std::endl;
    course->printGradeList();
}

void InstructorMenu::showMyInfo() const {
    std::cout << "Kullanıcı Bilgilerim:\n" << std::endl;
    instructor.printProperties();
    std::cout << "Sorumlu Olduğu Ders Sayısı: "
              << dept.coursesOfInstructor(&instructor).size() << std::endl;
}
