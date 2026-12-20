/**
 * @file    Enrollment.h
 * @author  Nazli Humbatova
 * @date    20.12.2026
 * @brief   WP-08: Bir ogrencinin tek bir derse kaydini ve notlarini tutan sinif.
 *
 * Her Enrollment bir Student* (sahiplik YOK; ogrenciyi Department yonetir),
 * dersteki her degerlendirme icin bir not (scores), hesaplanan ortalama ve
 * kesinlesen harf notunu tutar.
 *
 * scores[i], Course::assessments[i] degerlendirmesinin notudur. Girilmemis
 * notlar 0.0 olarak tutulur (PDF Sayfa 4).
 *
 * Not araligi (0..maxScore vb.) kontrolu Course::enterScore() icinde
 * Assessment::validateScore() ile yapilir; Enrollment yalnizca indeks
 * gecerliligini denetler.
 */
#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <cstddef>
#include <string>
#include <vector>

class Student;
class Assessment;

class Enrollment {
private:
    Student* student;              ///< Kayitli ogrenci (sahiplik yok)
    std::vector<double> scores;    ///< Degerlendirme sirasina gore notlar
    double average;                ///< 2 ondaliga yuvarlanmis, en fazla 100
    std::string letterGrade;       ///< Kesinlesmeden once "-"

public:
    /// @param student          nullptr olamaz (ValidationException)
    /// @param assessmentCount  baslangicta 0.0 ile doldurulacak not sayisi
    explicit Enrollment(Student* student, std::size_t assessmentCount = 0);

    // ---- Getter'lar
    Student* getStudent() const;
    int getStudentID() const;
    const std::vector<double>& getScores() const;
    double getScore(int index) const;            ///< gecersiz indeks -> ValidationException
    std::size_t getScoreCount() const;
    double getAverage() const;
    const std::string& getLetterGrade() const;

    /// Ilgili degerlendirmenin notunu kaydeder; gecersiz indekste
    /// ValidationException firlatir ve hicbir veri degismez.
    void setScore(int index, double score);

    /// Not vektorunu degerlendirme sayisina hizalar; yeni yerler 0.0 olur.
    void resizeScores(std::size_t count);

    /**
     * @brief Ortalamayi hesaplar, saklar ve dondurur.
     *
     * average = sum( assessments[i]->contribution(scores[i]) )
     *  - girilmemis not (scores'ta karsiligi olmayan) 0 sayilir,
     *  - sonuc 100'u gecerse 100 alinir,
     *  - iki ondaliga yuvarlanir.
     */
    double calculateAverage(const std::vector<Assessment*>& assessments);

    /// calculateAverage ile ayni hesap; nesneyi DEGISTIRMEZ (atomik finalize icin).
    double computeAverage(const std::vector<Assessment*>& assessments) const;

    /// Hesaplanan harf notunu kaydeder; bos metin -> ValidationException.
    void setLetterGrade(const std::string& grade);

    /// Tum degerlendirmelerde isPassing() saglaniyor mu? (or. sinav baraji)
    bool passesAll(const std::vector<Assessment*>& assessments) const;
};

#endif // ENROLLMENT_H
