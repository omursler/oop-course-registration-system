/*
 * Author: Nazli Humbatova
 * Date: 20.12.2026
 * Description: Enrollment class (WP-08). Bir ogrencinin bir derse kaydini,
 *              degerlendirme notlarini, ortalamasini ve harf notunu tutar.
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <string>
#include <vector>

class Student;
class Assessment;

class Enrollment {
private:
    Student* student;            // Kayitli ogrenci (sahiplik Department'tadir)
    std::vector<double> scores;  // Sirasi dersin assessments vektoruyle aynidir
    double average;              // finalizeGrades() ile hesaplanir
    std::string letterGrade;     // finalizeGrades() ile atanir

public:
    // assessmentCount: kayit anindaki degerlendirme sayisi; her not 0 ile baslar.
    Enrollment(Student* student, int assessmentCount = 0);

    Student* getStudent() const;
    int getStudentID() const;

    const std::vector<double>& getScores() const;
    double getScore(int index) const;
    int getScoreCount() const;

    // Notu kaydeder. Gecerlilik (0..getMaxScore) Course tarafindan
    // Assessment::validateScore() ile once denetlenir.
    void setScore(int index, double score);

    // Derse yeni bir degerlendirme eklendiginde 0 notlu yeni bir alan acar.
    void addScoreSlot();

    // Ortalama = contribution(score) toplami; 100'u gecerse 100 alinir.
    // Hesaplanan deger average alanina da yazilir.
    double calculateAverage(const std::vector<Assessment*>& assessments);

    // Tum degerlendirmelerin isPassing() kosulunu sagliyor mu?
    bool isPassingAll(const std::vector<Assessment*>& assessments) const;

    double getAverage() const;
    void setLetterGrade(const std::string& g);
    std::string getLetterGrade() const;
    bool hasLetterGrade() const;
};

#endif
