/**
 * @file    Course.h
 * @author  Nazli Humbatova
 * @date    20.12.2026
 * @brief   WP-09: Course sinifi ve durum makinesi (Open -> Grading -> Finalized).
 *
 * Korunan is kurallari (ihlalde exception firlatilir ve HICBIR veri degismez):
 *  1. Kayitli ogrenci sayisi kapasiteyi asamaz; ayni ogrenci en fazla 1 kez kaydolur.
 *  2. (Kredi siniri Department::enroll icinde denetlenir.)
 *  3. Degerlendirme agirliklari toplami 100'u asamaz; startGrading() yalnizca
 *     toplam tam 100 ve policy != nullptr iken calisir.
 *  4. Durum yalnizca ileri gider. addAssessment, setPolicy, setInstructor,
 *     enroll, drop yalnizca Open; enterScore, finalizeGrades yalnizca Grading.
 *
 * Sahiplik:
 *  - Course *-- Assessment (bilesim): eklenen Assessment* nesnelerini Course siler.
 *  - GradingPolicy*: setPolicy ile verilen nesneyi Course sahiplenir ve siler.
 *    Bu nedenle her derse AYRI (new ile olusturulmus) bir policy verilmelidir.
 *  - Instructor* ve Student*: sahiplik YOK (Department yonetir).
 *  - Bir ekleme islemi exception ile reddedilirse sahiplik cagirana kalir.
 */
#ifndef COURSE_H
#define COURSE_H

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "CourseStatus.h"
#include "Enrollment.h"

class Instructor;
class Student;
class Assessment;
class GradingPolicy;

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    std::vector<Assessment*> assessments;
    std::vector<Enrollment> enrollments;
    GradingPolicy* policy;

    /// Durum beklenen degilse CourseRuleException firlatir.
    void requireStatus(CourseStatus expected, const std::string& operation) const;
    /// Ogrencinin enrollments icindeki indeksi; yoksa -1.
    int indexOfStudent(int studentID) const;

public:
    Course(int courseID, const std::string& name, int credits, int capacity,
           Instructor* instructor = nullptr);
    ~Course();

    // Sahip olunan isaretciler yuzunden kopyalama yasak (cift delete onlenir).
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    // ---- Getter'lar
    int getID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    GradingPolicy* getPolicy() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    std::size_t getEnrollmentCount() const;
    double getTotalWeight() const;
    bool isEnrolled(int studentID) const;
    const Enrollment* findEnrollment(int studentID) const;   ///< yoksa nullptr

    // ---- Yalnizca Open durumunda
    void setInstructor(Instructor* newInstructor);
    void addAssessment(Assessment* assessment);
    void setPolicy(GradingPolicy* newPolicy);
    void enroll(Student* student);
    void drop(int studentID);

    // ---- Durum gecisleri ve not islemleri
    void startGrading();                                         ///< Open -> Grading
    void enterScore(int studentID, int index, double score);     ///< yalnizca Grading
    void finalizeGrades();                                       ///< Grading -> Finalized

    // ---- Cikti
    void printGradeList(std::ostream& os = std::cout) const;
    void printProperties(std::ostream& os = std::cout) const;
};

#endif // COURSE_H
