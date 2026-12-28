/*
 * Author: Nazli Humbatova
 * Date: 20.12.2026
 * Description: Implementation of the Department class (WP-10).
 */

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exceptions.h"
#include "Templates.h"   // WP-01: findByID, containsID, printAll

using namespace std;

Department::Department(const string& name) : name(name) {
    if (name.empty()) {
        throw ValidationException("Bolum adi bos olamaz.");
    }
}

Department::~Department() {
    for (Course* c : courses) {
        delete c;
    }
    for (User* u : users) {
        delete u;
    }
}

string Department::getName() const { return name; }
const vector<User*>& Department::getUsers() const { return users; }
const vector<Course*>& Department::getCourses() const { return courses; }

// ------------------------------------------------------------------------
// Kullanici ve ders ekleme
// ------------------------------------------------------------------------

void Department::addUser(User* u) {
    if (u == nullptr) {
        throw ValidationException("Kullanici bos olamaz.");
    }
    if (containsID(users, u->getID())) {
        int id = u->getID();
        // Reddedilen nesne silinir; zaten listede olan ayni nesneye dokunulmaz.
        if (findByID(users, id) != u) delete u;
        throw ValidationException(to_string(id) + " kimlikli kullanici zaten var.");
    }
    users.push_back(u);
}

void Department::addCourse(Course* c) {
    if (c == nullptr) {
        throw ValidationException("Ders bos olamaz.");
    }
    if (containsID(courses, c->getID())) {
        int id = c->getID();
        if (findByID(courses, id) != c) delete c;
        throw ValidationException(to_string(id) + " kimlikli ders zaten var.");
    }
    courses.push_back(c);
}

// ------------------------------------------------------------------------
// Giris ve arama
// ------------------------------------------------------------------------

User* Department::login(const string& user, const string& pass) const {
    for (User* u : users) {
        if (u->checkAccount(user, pass)) {
            return u;
        }
    }
    throw AuthException("Kullanici adi veya sifre hatali.");
}

Course* Department::findCourse(int courseID) const {
    Course* c = findByID(courses, courseID);
    if (c == nullptr) {
        throw NotFoundException(to_string(courseID) + " kimlikli ders bulunamadi.");
    }
    return c;
}

// ------------------------------------------------------------------------
// Kayit islemleri
// ------------------------------------------------------------------------

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw ValidationException("Ogrenci bos olamaz.");
    }
    Course* c = findCourse(courseID);

    // Ders acik degilse dogru hata mesaji Course::enroll()'dan gelsin.
    if (c->getStatus() != CourseStatus::Open) {
        c->enroll(s);   // CourseRuleException firlatir
    }

    // Kural 2: toplam kredi hicbir zaman maxCredits degerini asmaz.
    // Tekrar kayit durumunda Course::enroll() daha anlamli hata verir.
    if (!c->isEnrolled(s->getID())) {
        int after = totalCredits(s->getID()) + c->getCredits();
        if (after > s->getMaxCredits()) {
            throw CourseRuleException(
                "Kredi siniri asiliyor: " + to_string(after) + "/" +
                to_string(s->getMaxCredits()) + "."
            );
        }
    }

    // Kapasite ve tekrar kayit kontrolleri Course'ta yapilir.
    c->enroll(s);
}

void Department::drop(int studentID, int courseID) {
    findCourse(courseID)->drop(studentID);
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

vector<Course*> Department::coursesOfStudent(int studentID) const {
    vector<Course*> result;
    for (Course* c : courses) {
        if (c->isEnrolled(studentID)) {
            result.push_back(c);
        }
    }
    return result;
}

vector<Course*> Department::coursesOfInstructor(const Instructor* instructor) const {
    vector<Course*> result;
    for (Course* c : courses) {
        if (c->getInstructor() == instructor) {
            result.push_back(c);
        }
    }
    return result;
}

void Department::printCourses(ostream& os) const {
    printAll(courses, os);
}
