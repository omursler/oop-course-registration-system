/**
 * @file    Enrollment.cpp
 * @author  Nazli Humbatova
 * @date    20.12.2026
 * @brief   WP-08: Enrollment sinifinin gerceklestirimi.
 */
#include "Enrollment.h"

#include <cmath>

#include "Assessment.h"
#include "Exceptions.h"
#include "User.h"

namespace {
/// Degeri iki ondalik basamaga yuvarlar (or. 84.456 -> 84.46).
double roundTwoDecimals(double value) {
    return std::round(value * 100.0) / 100.0;
}
} // namespace

Enrollment::Enrollment(Student* student, std::size_t assessmentCount)
    : student(student), scores(assessmentCount, 0.0), average(0.0), letterGrade("-") {
    if (student == nullptr) {
        throw ValidationException("Kayit icin ogrenci nullptr olamaz.");
    }
}

// ------------------------------------------------------------ Getter'lar
Student* Enrollment::getStudent() const { return student; }
int Enrollment::getStudentID() const { return student->getID(); }
const std::vector<double>& Enrollment::getScores() const { return scores; }
std::size_t Enrollment::getScoreCount() const { return scores.size(); }
double Enrollment::getAverage() const { return average; }
const std::string& Enrollment::getLetterGrade() const { return letterGrade; }

double Enrollment::getScore(int index) const {
    if (index < 0 || static_cast<std::size_t>(index) >= scores.size()) {
        throw ValidationException("Gecersiz degerlendirme indeksi: " + std::to_string(index));
    }
    return scores[static_cast<std::size_t>(index)];
}

// ------------------------------------------------------------ Not islemleri
void Enrollment::setScore(int index, double score) {
    // Once dogrula, sonra degistir: hata durumunda veri degismez.
    if (index < 0 || static_cast<std::size_t>(index) >= scores.size()) {
        throw ValidationException("Gecersiz degerlendirme indeksi: " + std::to_string(index));
    }
    scores[static_cast<std::size_t>(index)] = score;
}

void Enrollment::resizeScores(std::size_t count) {
    scores.resize(count, 0.0);
}

double Enrollment::computeAverage(const std::vector<Assessment*>& assessments) const {
    double total = 0.0;
    for (std::size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] == nullptr) {
            throw ValidationException("Degerlendirme listesinde nullptr var.");
        }
        // Not henuz girilmemis / vektorde yoksa 0 sayilir.
        double score = (i < scores.size()) ? scores[i] : 0.0;
        total += assessments[i]->contribution(score);
    }
    if (total > 100.0) {
        total = 100.0;   // bonuslarla 100'u asan ortalama 100'e kirpilir
    }
    return roundTwoDecimals(total);
}

double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments) {
    average = computeAverage(assessments);   // hata olursa average degismez
    return average;
}

void Enrollment::setLetterGrade(const std::string& grade) {
    if (grade.empty()) {
        throw ValidationException("Harf notu bos olamaz.");
    }
    letterGrade = grade;
}

bool Enrollment::passesAll(const std::vector<Assessment*>& assessments) const {
    for (std::size_t i = 0; i < assessments.size(); ++i) {
        if (assessments[i] == nullptr) {
            throw ValidationException("Degerlendirme listesinde nullptr var.");
        }
        double score = (i < scores.size()) ? scores[i] : 0.0;
        if (!assessments[i]->isPassing(score)) {
            return false;
        }
    }
    return true;
}
