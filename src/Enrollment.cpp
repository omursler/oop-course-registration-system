/*
 * Author: Nazli Humbatova
 * Date: 20.12.2026
 * Description: Implementation of the Enrollment class (WP-08).
 */

#include "Enrollment.h"
#include "Student.h"
#include "Assessment.h"

#include <cmath>
#include "Exceptions.h"

using namespace std;

Enrollment::Enrollment(Student* student, int assessmentCount)
    : student(student), scores(), average(0.0), letterGrade("") {

    if (student == nullptr) {
        throw ValidationException("Kayit icin ogrenci bos olamaz.");
    }
    if (assessmentCount < 0) {
        throw ValidationException("Degerlendirme sayisi negatif olamaz.");
    }

    // Girilmemis notlar 0 sayilir.
    scores.assign(assessmentCount, 0.0);
}

Student* Enrollment::getStudent() const {
    return student;
}

int Enrollment::getStudentID() const {
    return student->getID();
}

const vector<double>& Enrollment::getScores() const {
    return scores;
}

double Enrollment::getScore(int index) const {
    if (index < 0 || index >= static_cast<int>(scores.size())) {
        throw ValidationException("Gecersiz degerlendirme sirasi: " + to_string(index));
    }
    return scores[index];
}

int Enrollment::getScoreCount() const {
    return static_cast<int>(scores.size());
}

void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= static_cast<int>(scores.size())) {
        throw ValidationException("Gecersiz degerlendirme sirasi: " + to_string(index));
    }
    if (!isfinite(score) || score < 0.0) {
        throw ValidationException("Not negatif veya gecersiz olamaz.");
    }
    scores[index] = score;
}

void Enrollment::addScoreSlot() {
    scores.push_back(0.0);
}

double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    if (assessments.size() != scores.size()) {
        throw ValidationException("Not sayisi ile degerlendirme sayisi uyusmuyor.");
    }

    // Once hesapla, sonra ata: hata olursa average degismez.
    double total = 0.0;
    for (size_t i = 0; i < assessments.size(); ++i) {
        total += assessments[i]->contribution(scores[i]);
    }
    if (total > 100.0) {
        total = 100.0;   // Proje bonusu ile 100'u asan ortalama 100'e indirilir
    }

    average = total;
    return average;
}

bool Enrollment::isPassingAll(const vector<Assessment*>& assessments) const {
    if (assessments.size() != scores.size()) {
        throw ValidationException("Not sayisi ile degerlendirme sayisi uyusmuyor.");
    }
    for (size_t i = 0; i < assessments.size(); ++i) {
        if (!assessments[i]->isPassing(scores[i])) {
            return false;
        }
    }
    return true;
}

double Enrollment::getAverage() const {
    return average;
}

void Enrollment::setLetterGrade(const string& g) {
    if (g.empty()) {
        throw ValidationException("Harf notu bos olamaz.");
    }
    letterGrade = g;
}

string Enrollment::getLetterGrade() const {
    return letterGrade;
}

bool Enrollment::hasLetterGrade() const {
    return !letterGrade.empty();
}
