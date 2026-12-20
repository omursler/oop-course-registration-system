/**
 * @file    Course.cpp
 * @author  Nazli Humbatova
 * @date    20.12.2026
 * @brief   WP-09: Course sinifinin gerceklestirimi.
 *
 * Her degistirici metot once TUM kontrolleri yapar, ancak hepsi gecerse
 * veriyi degistirir. Boylece reddedilen islem sonrasinda durum, kayit ve
 * not verisi aynen kalir.
 */
#include "Course.h"

#include <cmath>
#include <iomanip>

#include "Assessment.h"
#include "Exceptions.h"
#include "GradingPolicy.h"
#include "User.h"

namespace {
/// Ondalikli agirlik toplamlari icin karsilastirma toleransi.
constexpr double kWeightEpsilon = 1e-9;
} // namespace

// =================================================== Yapici / Yikici
Course::Course(int courseID, const std::string& name, int credits, int capacity,
               Instructor* instructor)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor), policy(nullptr) {
    if (courseID <= 0) throw ValidationException("Ders ID pozitif olmalidir.");
    if (name.empty()) throw ValidationException("Ders adi bos olamaz.");
    if (credits <= 0) throw ValidationException("Ders kredisi pozitif olmalidir.");
    if (capacity <= 0) throw ValidationException("Ders kapasitesi pozitif olmalidir.");
}

Course::~Course() {
    // Course *-- Assessment bilesimi: degerlendirmeler dersle birlikte yok olur.
    for (Assessment* a : assessments) {
        delete a;
    }
    delete policy;
    // instructor ve student isaretcileri Department'a aittir; burada silinmez.
}

// =================================================== Yardimcilar
void Course::requireStatus(CourseStatus expected, const std::string& operation) const {
    if (status != expected) {
        throw CourseRuleException(operation + " yalnizca " + toString(expected) +
                                  " durumunda yapilabilir (mevcut durum: " +
                                  toString(status) + ").");
    }
}

int Course::indexOfStudent(int studentID) const {
    for (std::size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudentID() == studentID) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// =================================================== Getter'lar
int Course::getID() const { return courseID; }
const std::string& Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
CourseStatus Course::getStatus() const { return status; }
Instructor* Course::getInstructor() const { return instructor; }
GradingPolicy* Course::getPolicy() const { return policy; }
const std::vector<Assessment*>& Course::getAssessments() const { return assessments; }
const std::vector<Enrollment>& Course::getEnrollments() const { return enrollments; }
std::size_t Course::getEnrollmentCount() const { return enrollments.size(); }
bool Course::isEnrolled(int studentID) const { return indexOfStudent(studentID) != -1; }

double Course::getTotalWeight() const {
    double total = 0.0;
    for (const Assessment* a : assessments) {
        total += a->getWeight();
    }
    return total;
}

const Enrollment* Course::findEnrollment(int studentID) const {
    int idx = indexOfStudent(studentID);
    return idx == -1 ? nullptr : &enrollments[static_cast<std::size_t>(idx)];
}

// =================================================== Open durumundaki islemler
void Course::setInstructor(Instructor* newInstructor) {
    requireStatus(CourseStatus::Open, "Ogretim elemani degisikligi");
    instructor = newInstructor;
}

void Course::addAssessment(Assessment* assessment) {
    requireStatus(CourseStatus::Open, "Degerlendirme ekleme");
    if (assessment == nullptr) {
        throw ValidationException("Degerlendirme nullptr olamaz.");
    }
    for (const Assessment* a : assessments) {
        if (a == assessment) {
            throw ValidationException("Ayni degerlendirme iki kez eklenemez.");
        }
    }
    // Kural 3: toplam agirlik 100'u asamaz.
    if (getTotalWeight() + assessment->getWeight() > 100.0 + kWeightEpsilon) {
        throw CourseRuleException("Toplam degerlendirme agirligi 100'u asamaz.");
    }

    // Kontroller tamam: once yer ayir (push_back sonradan hata vermesin),
    // sonra kayitlardaki not vektorlerini yeni degerlendirmeye hizala.
    assessments.reserve(assessments.size() + 1);
    for (Enrollment& e : enrollments) {
        e.resizeScores(assessments.size() + 1);
    }
    assessments.push_back(assessment);
}

void Course::setPolicy(GradingPolicy* newPolicy) {
    requireStatus(CourseStatus::Open, "Not politikasi atama");
    if (newPolicy == nullptr) {
        throw ValidationException("Not politikasi nullptr olamaz.");
    }
    if (newPolicy == policy) {
        return;   // ayni nesne: degisiklik yok
    }
    delete policy;   // eski politika Course'a aitti
    policy = newPolicy;
}

void Course::enroll(Student* student) {
    requireStatus(CourseStatus::Open, "Derse kayit");
    if (student == nullptr) {
        throw ValidationException("Ogrenci nullptr olamaz.");
    }
    // Kural 1: tekil kayit ve kapasite
    if (isEnrolled(student->getID())) {
        throw CourseRuleException("Ogrenci bu derse zaten kayitli.");
    }
    if (static_cast<int>(enrollments.size()) >= capacity) {
        throw CourseRuleException("Ders kapasitesi dolu.");
    }
    enrollments.emplace_back(student, assessments.size());
}

void Course::drop(int studentID) {
    requireStatus(CourseStatus::Open, "Dersten cekilme");
    int idx = indexOfStudent(studentID);
    if (idx == -1) {
        throw NotFoundException("Ogrenci bu derse kayitli degil: " + std::to_string(studentID));
    }
    enrollments.erase(enrollments.begin() + idx);
}

// =================================================== Durum gecisleri
void Course::startGrading() {
    requireStatus(CourseStatus::Open, "Not girisine baslama");
    // Kural 3: agirliklar toplami tam 100 olmali.
    if (std::fabs(getTotalWeight() - 100.0) > kWeightEpsilon) {
        throw CourseRuleException("Not girisine baslamak icin agirliklar toplami tam 100 olmalidir.");
    }
    if (policy == nullptr) {
        throw CourseRuleException("Not girisine baslamak icin bir not politikasi atanmalidir.");
    }
    // Guvence: tum not vektorleri degerlendirme sayisiyla ayni boyutta olsun.
    for (Enrollment& e : enrollments) {
        e.resizeScores(assessments.size());
    }
    status = CourseStatus::Grading;
}

void Course::enterScore(int studentID, int index, double score) {
    requireStatus(CourseStatus::Grading, "Not girisi");
    int idx = indexOfStudent(studentID);
    if (idx == -1) {
        throw NotFoundException("Ogrenci bu derse kayitli degil: " + std::to_string(studentID));
    }
    if (index < 0 || static_cast<std::size_t>(index) >= assessments.size()) {
        throw ValidationException("Gecersiz degerlendirme indeksi: " + std::to_string(index));
    }
    const Assessment* a = assessments[static_cast<std::size_t>(index)];
    if (!a->validateScore(score)) {
        throw ValidationException(a->getName() + " icin not 0 ile " +
                                  std::to_string(a->getMaxScore()) + " arasinda olmalidir.");
    }
    enrollments[static_cast<std::size_t>(idx)].setScore(index, score);
}

void Course::finalizeGrades() {
    requireStatus(CourseStatus::Grading, "Notlari kesinlestirme");
    if (policy == nullptr) {
        throw CourseRuleException("Not politikasi atanmamis.");
    }

    // 1. asama: tum sonuclari GECICI olarak hesapla (nesneler degismez).
    //    Herhangi bir ogrencide hata olursa hicbir kayit degismemis olur.
    std::vector<std::string> letters;
    letters.reserve(enrollments.size());
    for (const Enrollment& e : enrollments) {
        double avg = e.computeAverage(assessments);
        bool passed = e.passesAll(assessments);
        std::string letter = policy->letterFor(avg, passed);
        if (letter.empty()) {
            throw CourseRuleException("Not politikasi bos harf notu dondurdu.");
        }
        letters.push_back(letter);
    }

    // 2. asama: hepsi basarili, sonuclari kaydet (bu adimlar hata vermez).
    for (std::size_t i = 0; i < enrollments.size(); ++i) {
        enrollments[i].calculateAverage(assessments);
        enrollments[i].setLetterGrade(letters[i]);
    }
    status = CourseStatus::Finalized;
}

// =================================================== Cikti
void Course::printGradeList(std::ostream& os) const {
    const std::ios_base::fmtflags oldFlags = os.flags();
    const std::streamsize oldPrecision = os.precision();

    os << "Ders: " << courseID << " - " << name
       << " | Durum: " << toString(status) << '\n';
    if (policy != nullptr) {
        os << "Not politikasi: " << policy->getName() << '\n';
    }

    // Baslik satiri
    os << std::left << std::setw(8) << "ID" << std::setw(22) << "Ad Soyad";
    for (const Assessment* a : assessments) {
        os << std::right << std::setw(12) << a->getName();
    }
    os << std::right << std::setw(10) << "Ortalama" << std::setw(7) << "Harf" << '\n';

    const std::size_t lineWidth = 8 + 22 + 12 * assessments.size() + 10 + 7;
    os << std::string(lineWidth, '-') << '\n';

    // Ogrenci satirlari: tum notlar ve ortalama iki ondalik basamakla
    os << std::fixed << std::setprecision(2);
    for (const Enrollment& e : enrollments) {
        os << std::left << std::setw(8) << e.getStudentID()
           << std::setw(22) << e.getStudent()->getName();
        for (double s : e.getScores()) {
            os << std::right << std::setw(12) << s;
        }
        os << std::right << std::setw(10) << e.getAverage()
           << std::setw(7) << e.getLetterGrade() << '\n';
    }
    if (enrollments.empty()) {
        os << "(Kayitli ogrenci yok)\n";
    }

    os.flags(oldFlags);
    os.precision(oldPrecision);
}

void Course::printProperties(std::ostream& os) const {
    const std::ios_base::fmtflags oldFlags = os.flags();
    const std::streamsize oldPrecision = os.precision();

    os << "Ders ID: " << courseID << " | Ad: " << name
       << " | Kredi: " << credits
       << " | Kontenjan: " << enrollments.size() << "/" << capacity
       << " | Durum: " << toString(status) << '\n';
    os << "    Ogretim elemani: "
       << (instructor != nullptr ? instructor->getTitle() + " " + instructor->getName()
                                 : std::string("(atanmamis)"))
       << '\n';
    os << "    Not politikasi: " << (policy != nullptr ? policy->getName() : "(atanmamis)") << '\n';
    os << std::fixed << std::setprecision(2);
    os << "    Degerlendirmeler (toplam agirlik " << getTotalWeight() << "):\n";
    for (std::size_t i = 0; i < assessments.size(); ++i) {
        os << "      [" << i << "] " << assessments[i]->getName()
           << " (" << assessments[i]->getType() << ") agirlik: "
           << assessments[i]->getWeight() << '\n';
    }

    os.flags(oldFlags);
    os.precision(oldPrecision);
}
