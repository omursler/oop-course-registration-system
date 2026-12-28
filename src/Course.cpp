/*
 * Author: Nazli Humbatova
 * Date: 20.12.2026
 * Description: Implementation of the Course class and its state machine (WP-09).
 */

#include "Course.h"
#include "Student.h"
#include "Instructor.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "Exceptions.h"

#include <cmath>
#include <iomanip>

using namespace std;

// Agirlik karsilastirmalarinda kayan nokta hatalarini tolere etmek icin.
static const double WEIGHT_EPSILON = 1e-6;

// ------------------------------------------------------------------------
// Constructor / Destructor
// ------------------------------------------------------------------------

Course::Course(int courseID, const string& name, int credits, int capacity,
               Instructor* instructor, GradingPolicy* policy)
    : courseID(courseID), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor),
      assessments(), enrollments(), policy(nullptr) {

    // Hatali parametrede, sahipligi alinan policy sizdirilmasin.
    try {
        if (courseID <= 0)  throw ValidationException("Ders kimligi pozitif olmali.");
        if (name.empty())   throw ValidationException("Ders adi bos olamaz.");
        if (credits <= 0)   throw ValidationException("Ders kredisi pozitif olmali.");
        if (capacity <= 0)  throw ValidationException("Ders kapasitesi pozitif olmali.");
        if (instructor == nullptr)
            throw ValidationException("Dersin bir ogretim elemani olmali.");
    } catch (...) {
        delete policy;
        throw;
    }

    // Her dersin bir politikasi olmali: verilmediyse harf notu kullanilir.
    this->policy = (policy != nullptr) ? policy : new LetterGrading();
}

Course::~Course() {
    for (Assessment* a : assessments) {
        delete a;
    }
    delete policy;
}

// ------------------------------------------------------------------------
// Yardimci metotlar
// ------------------------------------------------------------------------

void Course::requireStatus(CourseStatus expected, const string& action) const {
    if (status != expected) {
        throw CourseRuleException(
            to_string(courseID) + " " + name + ": '" + action +
            "' islemi yalnizca " + toString(expected) +
            " durumunda yapilabilir (mevcut: " + toString(status) + ")."
        );
    }
}

int Course::indexOf(int studentID) const {
    for (size_t i = 0; i < enrollments.size(); ++i) {
        if (enrollments[i].getStudentID() == studentID) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ------------------------------------------------------------------------
// Getter'lar
// ------------------------------------------------------------------------

int Course::getID() const { return courseID; }
string Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
int Course::getCapacity() const { return capacity; }
CourseStatus Course::getStatus() const { return status; }
Instructor* Course::getInstructor() const { return instructor; }
GradingPolicy* Course::getPolicy() const { return policy; }
const vector<Assessment*>& Course::getAssessments() const { return assessments; }
const vector<Enrollment>& Course::getEnrollments() const { return enrollments; }

int Course::getEnrolledCount() const {
    return static_cast<int>(enrollments.size());
}

double Course::getTotalWeight() const {
    double total = 0.0;
    for (const Assessment* a : assessments) {
        total += a->getWeight();
    }
    return total;
}

bool Course::isFull() const {
    return getEnrolledCount() >= capacity;
}

bool Course::isEnrolled(int studentID) const {
    return indexOf(studentID) != -1;
}

const Enrollment& Course::getEnrollment(int studentID) const {
    int i = indexOf(studentID);
    if (i == -1) {
        throw NotFoundException(to_string(studentID) +
                                " numarali ogrenci bu derse kayitli degil.");
    }
    return enrollments[i];
}

// ------------------------------------------------------------------------
// Open durumundaki islemler (Kural 1, 3 ve 4)
// ------------------------------------------------------------------------

void Course::addAssessment(Assessment* a) {
    if (a == nullptr) {
        throw ValidationException("Degerlendirme bos olamaz.");
    }
    // Ayni nesne iki kez eklenirse iki kez silinirdi; dokunmadan reddet.
    for (const Assessment* existing : assessments) {
        if (existing == a) {
            throw ValidationException("Bu degerlendirme derse zaten ekli.");
        }
    }

    try {
        requireStatus(CourseStatus::Open, "degerlendirme ekleme");

        // Kural 3: toplam agirlik hicbir zaman 100'u asmaz.
        double newTotal = getTotalWeight() + a->getWeight();
        if (newTotal > 100.0 + WEIGHT_EPSILON) {
            throw CourseRuleException(
                "Toplam agirlik 100'u asamaz (mevcut: " +
                to_string(getTotalWeight()) + ", eklenen: " +
                to_string(a->getWeight()) + ")."
            );
        }
    } catch (...) {
        delete a;   // Sahiplik alindi; reddedilen nesne sizdirilmaz.
        throw;
    }

    assessments.push_back(a);
    // Mevcut kayitlarin not listesi degerlendirmelerle ayni sirada kalir.
    for (Enrollment& e : enrollments) {
        e.addScoreSlot();
    }
}

void Course::setPolicy(GradingPolicy* p) {
    if (p == nullptr) {
        throw ValidationException("Notlandirma politikasi bos olamaz.");
    }
    try {
        requireStatus(CourseStatus::Open, "notlandirma politikasi degistirme");
    } catch (...) {
        if (p != policy) delete p;   // Kullanilan politika silinmez.
        throw;
    }
    if (p != policy) {
        delete policy;
        policy = p;
    }
}

void Course::enroll(Student* s) {
    if (s == nullptr) {
        throw ValidationException("Ogrenci bos olamaz.");
    }
    requireStatus(CourseStatus::Open, "kayit");

    // Kural 1: ayni ogrenci en fazla bir kez kayitli olur.
    if (isEnrolled(s->getID())) {
        throw CourseRuleException(to_string(s->getID()) +
                                  " numarali ogrenci bu derse zaten kayitli.");
    }
    // Kural 1: ogrenci sayisi kapasiteyi asmaz.
    if (isFull()) {
        throw CourseRuleException(to_string(courseID) + " " + name +
                                  " dersinin kapasitesi dolu (" +
                                  to_string(capacity) + ").");
    }

    enrollments.push_back(Enrollment(s, static_cast<int>(assessments.size())));
}

void Course::drop(int studentID) {
    requireStatus(CourseStatus::Open, "dersi birakma");

    int i = indexOf(studentID);
    if (i == -1) {
        throw NotFoundException(to_string(studentID) +
                                " numarali ogrenci bu derse kayitli degil.");
    }
    enrollments.erase(enrollments.begin() + i);
}

// ------------------------------------------------------------------------
// Durum gecisleri (Kural 4: yalnizca ileri)
// ------------------------------------------------------------------------

void Course::startGrading() {
    requireStatus(CourseStatus::Open, "not girisini baslatma");

    // Kural 3: not girisi yalnizca toplam agirlik tam 100 iken baslar.
    if (fabs(getTotalWeight() - 100.0) > WEIGHT_EPSILON) {
        throw CourseRuleException(
            "Not girisi icin toplam agirlik tam 100 olmali (mevcut: " +
            to_string(getTotalWeight()) + ")."
        );
    }
    status = CourseStatus::Grading;
}

void Course::finalizeGrades() {
    requireStatus(CourseStatus::Grading, "notlari kesinlestirme");

    // Sonuclar once bir kopyada hesaplanir; bir hata olursa ders degismez.
    vector<Enrollment> results = enrollments;
    for (Enrollment& e : results) {
        double avg = e.calculateAverage(assessments);
        bool passed = e.isPassingAll(assessments);
        e.setLetterGrade(policy->letterFor(avg, passed));
    }

    enrollments.swap(results);
    status = CourseStatus::Finalized;
}

// ------------------------------------------------------------------------
// Grading durumundaki islemler
// ------------------------------------------------------------------------

void Course::enterScore(int studentID, int index, double score) {
    requireStatus(CourseStatus::Grading, "not girisi");

    int i = indexOf(studentID);
    if (i == -1) {
        throw NotFoundException(to_string(studentID) +
                                " numarali ogrenci bu derse kayitli degil.");
    }
    if (index < 0 || index >= static_cast<int>(assessments.size())) {
        throw ValidationException("Gecersiz degerlendirme sirasi: " + to_string(index));
    }

    // Notun 0..getMaxScore() araliginda oldugunu degerlendirme denetler
    // (Assessment::validateScore std::out_of_range firlatir).
    assessments[index]->validateScore(score);
    enrollments[i].setScore(index, score);
}

// ------------------------------------------------------------------------
// Yazdirma
// ------------------------------------------------------------------------

void Course::printGradeList(ostream& os) const {
    os << courseID << " " << name << " (" << toString(status) << ")\n";

    os << left << setw(8) << "No" << setw(22) << "Ad Soyad";
    for (const Assessment* a : assessments) {
        os << right << setw(12) << a->getName();
    }
    os << right << setw(10) << "Ortalama" << "  " << left << "Harf" << "\n";

    os << fixed << setprecision(2);
    for (const Enrollment& e : enrollments) {
        os << left << setw(8) << e.getStudentID()
           << setw(22) << e.getStudent()->getName();
        for (double score : e.getScores()) {
            os << right << setw(12) << score;
        }
        if (status == CourseStatus::Finalized) {
            os << right << setw(10) << e.getAverage() << "  "
               << left << e.getLetterGrade();
        } else {
            os << right << setw(10) << "-" << "  " << left << "-";
        }
        os << "\n";
    }
    os.unsetf(ios::fixed);
    os << setprecision(6);
}

void Course::printProperties(ostream& os) const {
    os << courseID << " " << name << " (" << credits << " kredi) | "
       << instructor->getName() << " | "
       << getEnrolledCount() << "/" << capacity << " | "
       << toString(status) << "\n";
}
