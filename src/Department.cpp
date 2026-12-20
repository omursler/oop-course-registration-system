/**
 * @file    Department.cpp
 * @author  Nazli Humbatova
 * @date    20.12.2026
 * @brief   WP-10: Department sinifinin gerceklestirimi.
 */
#include "Department.h"

#include <iomanip>

#include "Assessment.h"
#include "Course.h"
#include "Exceptions.h"
#include "Templates.h"
#include "User.h"

Department::Department(const std::string& name) : name(name) {
    if (name.empty()) {
        throw ValidationException("Bolum adi bos olamaz.");
    }
}

Department::~Department() {
    // Once dersler silinir (dersler kullanicilara isaret eder ama sahip degildir),
    // ardindan kullanicilar. User'in sanal yikicisi sayesinde Student/Instructor
    // nesneleri dogru sekilde yok edilir.
    for (Course* c : courses) {
        delete c;
    }
    for (User* u : users) {
        delete u;
    }
}

const std::string& Department::getName() const { return name; }
const std::vector<User*>& Department::getUsers() const { return users; }
const std::vector<Course*>& Department::getCourses() const { return courses; }

// =================================================== Ekleme
void Department::addUser(User* user) {
    if (user == nullptr) {
        throw ValidationException("Kullanici nullptr olamaz.");
    }
    for (const User* u : users) {
        if (u == user || u->getID() == user->getID()) {
            throw ValidationException("Bu ID ile kayitli bir kullanici zaten var: " +
                                      std::to_string(user->getID()));
        }
        if (u->getUsername() == user->getUsername()) {
            throw ValidationException("Bu kullanici adi zaten kullaniliyor: " + user->getUsername());
        }
    }
    users.push_back(user);
}

void Department::addCourse(Course* course) {
    if (course == nullptr) {
        throw ValidationException("Ders nullptr olamaz.");
    }
    if (containsID(courses, course->getID())) {
        throw ValidationException("Bu ID ile kayitli bir ders zaten var: " +
                                  std::to_string(course->getID()));
    }
    courses.push_back(course);
}

// =================================================== UML metotlari
User* Department::login(const std::string& user, const std::string& pass) const {
    for (User* u : users) {
        if (u->checkAccount(user, pass)) {
            return u;
        }
    }
    throw AuthException("Hatali kullanici adi veya sifre.");
}

Course* Department::findCourse(int courseID) const {
    Course* course = findByID(courses, courseID);
    if (course == nullptr) {
        throw NotFoundException("Ders bulunamadi: " + std::to_string(courseID));
    }
    return course;
}

User* Department::findUser(int userID) const {
    return findByID(users, userID);
}

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (const Course* c : courses) {
        if (c->isEnrolled(studentID)) {
            total += c->getCredits();
        }
    }
    return total;
}

void Department::enroll(Student* s, int courseID) {
    // Tum kontroller veri degistirilmeden ONCE yapilir.
    if (s == nullptr) {
        throw ValidationException("Ogrenci nullptr olamaz.");
    }
    if (findUser(s->getID()) != s) {
        throw NotFoundException("Ogrenci bu bolume kayitli degil: " + std::to_string(s->getID()));
    }
    Course* course = findCourse(courseID);   // yoksa NotFoundException

    // Kural 2: ogrenciye ozel kredi siniri
    int current = totalCredits(s->getID());
    if (!course->isEnrolled(s->getID()) &&
        current + course->getCredits() > s->getMaxCredits()) {
        throw CourseRuleException("Kredi siniri asiliyor: mevcut " + std::to_string(current) +
                                  " + " + std::to_string(course->getCredits()) +
                                  " > " + std::to_string(s->getMaxCredits()));
    }

    // Kural 1, 4 (tekil kayit, kapasite, Open durumu) Course::enroll icinde
    // denetlenir; o da hata durumunda hicbir seyi degistirmez.
    course->enroll(s);
}

// =================================================== Listeleme
void Department::listCourses(std::ostream& os) const {
    os << "=== " << name << " - Tum Dersler ===\n";
    if (courses.empty()) {
        os << "(Ders yok)\n";
        return;
    }
    printAll(courses, os);
}

void Department::listInstructorCourses(const Instructor* instructor, std::ostream& os) const {
    if (instructor == nullptr) {
        throw ValidationException("Ogretim elemani nullptr olamaz.");
    }
    os << "=== " << instructor->getTitle() << " " << instructor->getName()
       << " - Verdigi Dersler ===\n";
    bool any = false;
    for (const Course* c : courses) {
        if (c->getInstructor() == instructor) {
            c->printProperties(os);
            any = true;
        }
    }
    if (!any) {
        os << "(Ders yok)\n";
    }
}

void Department::listStudentCourses(const Student* student, std::ostream& os) const {
    if (student == nullptr) {
        throw ValidationException("Ogrenci nullptr olamaz.");
    }
    const std::ios_base::fmtflags oldFlags = os.flags();
    const std::streamsize oldPrecision = os.precision();

    os << "=== " << student->getName() << " - Dersler ve Notlar ===\n";
    os << std::fixed << std::setprecision(2);
    bool any = false;
    for (const Course* c : courses) {
        const Enrollment* e = c->findEnrollment(student->getID());
        if (e == nullptr) {
            continue;
        }
        any = true;
        os << c->getID() << " - " << c->getName() << " (" << c->getCredits()
           << " kredi, " << toString(c->getStatus()) << ")\n";
        const std::vector<Assessment*>& as = c->getAssessments();
        for (std::size_t i = 0; i < as.size() && i < e->getScoreCount(); ++i) {
            os << "    " << as[i]->getName() << ": " << e->getScores()[i] << '\n';
        }
        if (c->getStatus() == CourseStatus::Finalized) {
            os << "    Ortalama: " << e->getAverage() << " | Harf: " << e->getLetterGrade() << '\n';
        }
    }
    if (!any) {
        os << "(Kayitli ders yok)\n";
    }
    os << "Toplam kredi: " << totalCredits(student->getID())
       << " / " << student->getMaxCredits() << '\n';

    os.flags(oldFlags);
    os.precision(oldPrecision);
}
