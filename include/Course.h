/*
 * Author: Nazli Humbatova
 * Date: 20.12.2026
 * Description: Course class and its state machine (WP-09).
 *
 *   Open --startGrading()--> Grading --finalizeGrades()--> Finalized
 *
 *   Open      : degerlendirme, notlandirma politikasi ve kayitlar degisebilir.
 *   Grading   : yalnizca not girilir (enterScore).
 *   Finalized : ortalama ve harf notlari kesinlesmistir; hicbir sey degismez.
 *
 * Kural bozan her islem exception firlatir ve hicbir veriyi degistirmez
 * (Exceptions.h): gecersiz parametre -> ValidationException,
 * kural/durum ihlali -> CourseRuleException, kayit yok -> NotFoundException.
 */

#ifndef COURSE_H
#define COURSE_H

#include <iostream>
#include <string>
#include <vector>

#include "CourseStatus.h"   // WP-01: enum class CourseStatus ve toString()
#include "Enrollment.h"

class Student;
class Instructor;
class Assessment;
class GradingPolicy;

class Course {
private:
    int courseID;
    std::string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;                 // Sahiplik Department'tadir
    std::vector<Assessment*> assessments;   // Course sahiptir (composition)
    std::vector<Enrollment> enrollments;    // Course sahiptir (composition)
    GradingPolicy* policy;                  // Course sahiptir

    void requireStatus(CourseStatus expected, const std::string& action) const;
    int indexOf(int studentID) const;       // Bulamazsa -1

public:
    // policy nullptr verilirse varsayilan olarak LetterGrading kullanilir,
    // boylece her dersin daima bir politikasi olur.
    Course(int courseID, const std::string& name, int credits, int capacity,
           Instructor* instructor, GradingPolicy* policy = nullptr);
    ~Course();

    // Sahip olunan pointer'lar nedeniyle kopyalama kapatilmistir.
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    // --- Getter'lar ---
    int getID() const;
    std::string getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    GradingPolicy* getPolicy() const;
    const std::vector<Assessment*>& getAssessments() const;
    const std::vector<Enrollment>& getEnrollments() const;
    int getEnrolledCount() const;
    double getTotalWeight() const;
    bool isFull() const;
    bool isEnrolled(int studentID) const;
    const Enrollment& getEnrollment(int studentID) const;

    // --- Open durumunda yapilan islemler ---
    // Course pointer'in sahipligini ALIR. Islem reddedilirse nesneyi siler.
    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    // Kapasite ve tekrar kayit kontrolu yapar. Kredi kontrolu icin
    // Department::enroll() kullanilmalidir.
    void enroll(Student* s);
    void drop(int studentID);

    // --- Durum gecisleri ---
    void startGrading();      // Open -> Grading (toplam agirlik tam 100 olmali)
    void finalizeGrades();    // Grading -> Finalized

    // --- Grading durumunda yapilan islemler ---
    void enterScore(int studentID, int index, double score);

    // --- Yazdirma ---
    void printGradeList(std::ostream& os = std::cout) const;
    void printProperties(std::ostream& os = std::cout) const;
};

#endif
