/*
 * Author: Nazli Humbatova
 * Date: 20.12.2026
 * Description: Unit tests for Enrollment, Course and Department classes (WP-11).
 *              Sartnamedeki 4 kural ve not hesabi ornegi test edilir.
 */

#include <iostream>
#include <sstream>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include "Exceptions.h"
#include <string>

#include "Enrollment.h"
#include "Course.h"
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

using namespace std;

static int passedChecks = 0;

bool isClose(double a, double b) {
    return fabs(a - b) < 1e-6;
}

// Verilen islem beklenen exception turunu firlatiyor mu?
template <typename ExceptionType, typename Func>
void expectThrow(Func f) {
    bool caught = false;
    try {
        f();
    } catch (const ExceptionType&) {
        caught = true;
    }
    assert(caught);
    ++passedChecks;
}

#define CHECK(cond) do { assert(cond); ++passedChecks; } while (0)

// Sartnamedeki ornek ders: Midterm %30, Homework %20 (10 uzerinden),
// Final %50 (minScore 40).
static Course* makeSampleCourse(Instructor* ins, int id = 101, int capacity = 40) {
    Course* c = new Course(id, "Nesne Tabanli Programlama I", 4, capacity, ins);
    c->addAssessment(new Exam("Midterm", 30.0));
    c->addAssessment(new Homework("Homework", 20.0, 10.0));
    c->addAssessment(new Exam("Final", 50.0, 40.0));
    return c;
}

// ======================================================================
// WP-08: Enrollment
// ======================================================================
static void testEnrollment() {
    Student s(1001, "Ali Kaya", "akaya", "12345");

    Enrollment e(&s, 3);
    CHECK(e.getStudent() == &s);
    CHECK(e.getStudentID() == 1001);
    CHECK(e.getScoreCount() == 3);
    CHECK(isClose(e.getScore(0), 0.0));          // girilmemis not 0 sayilir
    CHECK(!e.hasLetterGrade());

    e.setScore(0, 70.0);
    e.setScore(1, 8.0);
    e.setScore(2, 60.0);
    CHECK(isClose(e.getScore(1), 8.0));

    expectThrow<ValidationException>([] { Enrollment bad(nullptr, 1); });
    expectThrow<ValidationException>([&] { e.setScore(3, 50.0); });
    expectThrow<ValidationException>([&] { e.setScore(-1, 50.0); });
    expectThrow<ValidationException>([&] { e.setScore(0, -1.0); });
    CHECK(isClose(e.getScore(0), 70.0));          // hatali islem veriyi degistirmez

    // Sartname ornegi: 21 + 16 + 30 = 67.00
    Exam midterm("Midterm", 30.0);
    Homework hw("Homework", 20.0, 10.0);
    Exam fin("Final", 50.0, 40.0);
    vector<Assessment*> list = { &midterm, &hw, &fin };
    CHECK(isClose(e.calculateAverage(list), 67.0));
    CHECK(isClose(e.getAverage(), 67.0));
    CHECK(e.isPassingAll(list));

    e.setScore(2, 35.0);                          // final minScore altinda
    CHECK(!e.isPassingAll(list));

    // 100'u asan ortalama 100'e indirilir (proje bonusu).
    Project p("Project", 100.0, 10.0);
    Enrollment bonus(&s, 1);
    bonus.setScore(0, 110.0);
    vector<Assessment*> one = { &p };
    CHECK(isClose(bonus.calculateAverage(one), 100.0));

    // Sayi uyusmazligi
    expectThrow<ValidationException>([&] { bonus.calculateAverage(list); });

    e.setLetterGrade("DC");
    CHECK(e.hasLetterGrade());
    CHECK(e.getLetterGrade() == "DC");
    expectThrow<ValidationException>([&] { e.setLetterGrade(""); });

    // Yeni degerlendirme alani
    e.addScoreSlot();
    CHECK(e.getScoreCount() == 4);
    CHECK(isClose(e.getScore(3), 0.0));

    cout << "[OK] Enrollment (WP-08)" << endl;
}

// ======================================================================
// WP-09: Course ve durum makinesi
// ======================================================================
static void testCourseConstruction() {
    Instructor ins(2001, "Dr. Ayse Yilmaz", "ayilmaz", "pass", "Dr.");

    Course c(101, "OOP I", 4, 2, &ins);
    CHECK(c.getID() == 101);
    CHECK(c.getName() == "OOP I");
    CHECK(c.getCredits() == 4);
    CHECK(c.getCapacity() == 2);
    CHECK(c.getInstructor() == &ins);
    CHECK(c.getStatus() == CourseStatus::Open);
    CHECK(c.getPolicy() != nullptr);              // varsayilan LetterGrading
    CHECK(c.getEnrolledCount() == 0);

    expectThrow<ValidationException>([&] { Course x(0, "A", 3, 10, &ins); });
    expectThrow<ValidationException>([&] { Course x(1, "", 3, 10, &ins); });
    expectThrow<ValidationException>([&] { Course x(1, "A", 0, 10, &ins); });
    expectThrow<ValidationException>([&] { Course x(1, "A", 3, 0, &ins); });
    expectThrow<ValidationException>([&] { Course x(1, "A", 3, 10, nullptr); });

    CHECK(toString(CourseStatus::Finalized) == "Finalized");
    cout << "[OK] Course olusturma" << endl;
}

static void testRule1CapacityAndDuplicate() {
    Instructor ins(2001, "Dr. Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    Student s1(1001, "Ali Kaya", "akaya", "1");
    Student s2(1002, "Ayse Demir", "ademir", "2");
    Student s3(1003, "Mehmet Can", "mcan", "3");

    Course c(101, "OOP I", 4, 2, &ins);
    c.enroll(&s1);
    expectThrow<CourseRuleException>([&] { c.enroll(&s1); });   // tekrar kayit
    c.enroll(&s2);
    CHECK(c.isFull());
    expectThrow<CourseRuleException>([&] { c.enroll(&s3); });       // kapasite
    CHECK(c.getEnrolledCount() == 2);
    CHECK(!c.isEnrolled(1003));

    c.drop(1001);
    CHECK(!c.isEnrolled(1001));
    expectThrow<NotFoundException>([&] { c.drop(1001); });
    c.enroll(&s3);                                           // yer acildi
    CHECK(c.isEnrolled(1003));
    expectThrow<ValidationException>([&] { c.enroll(nullptr); });

    cout << "[OK] Kural 1: kapasite ve tekrar kayit" << endl;
}

static void testRule3Weights() {
    Instructor ins(2001, "Dr. Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    Course c(101, "OOP I", 4, 10, &ins);

    c.addAssessment(new Exam("Midterm", 40.0));
    c.addAssessment(new Homework("HW", 30.0, 10.0));
    CHECK(isClose(c.getTotalWeight(), 70.0));

    // Toplam 100'u asamaz; reddedilen nesneyi Course siler (sizinti yok).
    expectThrow<CourseRuleException>([&] { c.addAssessment(new Exam("Final", 40.0)); });
    CHECK(c.getAssessments().size() == 2);
    CHECK(isClose(c.getTotalWeight(), 70.0));
    expectThrow<ValidationException>([&] { c.addAssessment(nullptr); });

    // Toplam tam 100 degilken not girisi baslamaz.
    expectThrow<CourseRuleException>([&] { c.startGrading(); });
    CHECK(c.getStatus() == CourseStatus::Open);

    c.addAssessment(new Project("Project", 30.0, 10.0));
    CHECK(isClose(c.getTotalWeight(), 100.0));
    c.startGrading();
    CHECK(c.getStatus() == CourseStatus::Grading);

    // Kayitli ogrenciye sonradan eklenen degerlendirme icin not alani acilir.
    Course d(102, "Veri Yapilari", 3, 10, &ins);
    Student s(1001, "Ali Kaya", "akaya", "1");
    d.enroll(&s);
    d.addAssessment(new Exam("Final", 100.0));
    CHECK(d.getEnrollment(1001).getScoreCount() == 1);

    cout << "[OK] Kural 3: toplam agirlik" << endl;
}

static void testRule4StateMachine() {
    Instructor ins(2001, "Dr. Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    Student s1(1001, "Ali Kaya", "akaya", "1");
    Student s2(1002, "Ayse Demir", "ademir", "2");
    Student s3(1003, "Mehmet Can", "mcan", "3");

    Course* c = makeSampleCourse(&ins);
    c->enroll(&s1);
    c->enroll(&s2);

    // Open: not girilemez, kesinlestirilemez
    expectThrow<CourseRuleException>([&] { c->enterScore(1001, 0, 70.0); });
    expectThrow<CourseRuleException>([&] { c->finalizeGrades(); });

    c->startGrading();
    expectThrow<CourseRuleException>([&] { c->startGrading(); });   // tekrar gecis yok

    // Grading: kayit, degerlendirme ve politika degismez
    expectThrow<CourseRuleException>([&] { c->enroll(&s3); });
    expectThrow<CourseRuleException>([&] { c->drop(1001); });
    expectThrow<CourseRuleException>([&] { c->addAssessment(new Exam("Quiz", 1.0)); });
    expectThrow<CourseRuleException>([&] { c->setPolicy(new PassFailGrading()); });

    // Grading: not girisi
    c->enterScore(1001, 0, 70.0);
    c->enterScore(1001, 1, 8.0);
    c->enterScore(1001, 2, 60.0);
    c->enterScore(1002, 0, 85.0);
    c->enterScore(1002, 1, 10.0);
    c->enterScore(1002, 2, 35.0);

    // Gecersiz notlar reddedilir ve veri degismez
    expectThrow<out_of_range>([&] { c->enterScore(1001, 1, 11.0); });   // HW 10 uzerinden
    expectThrow<out_of_range>([&] { c->enterScore(1001, 0, -5.0); });
    expectThrow<ValidationException>([&] { c->enterScore(1001, 3, 50.0); });   // gecersiz sira
    expectThrow<NotFoundException>([&] { c->enterScore(9999, 0, 50.0); });
    CHECK(isClose(c->getEnrollment(1001).getScore(1), 8.0));

    c->finalizeGrades();
    CHECK(c->getStatus() == CourseStatus::Finalized);

    // Sartname ornegi: Ali 67.00 DC, Ayse 63.00 ama final < 40 oldugu icin FF
    CHECK(isClose(c->getEnrollment(1001).getAverage(), 67.0));
    CHECK(c->getEnrollment(1001).getLetterGrade() == "DC");
    CHECK(isClose(c->getEnrollment(1002).getAverage(), 63.0));
    CHECK(c->getEnrollment(1002).getLetterGrade() == "FF");

    // Finalized: hicbir sey degismez
    expectThrow<CourseRuleException>([&] { c->enterScore(1001, 0, 100.0); });
    expectThrow<CourseRuleException>([&] { c->finalizeGrades(); });
    expectThrow<CourseRuleException>([&] { c->startGrading(); });
    expectThrow<CourseRuleException>([&] { c->enroll(&s3); });
    CHECK(isClose(c->getEnrollment(1001).getScore(0), 70.0));

    // Not listesi
    ostringstream os;
    c->printGradeList(os);
    string out = os.str();
    CHECK(out.find("Finalized") != string::npos);
    CHECK(out.find("Ali Kaya") != string::npos);
    CHECK(out.find("67.00") != string::npos);
    CHECK(out.find("DC") != string::npos);
    CHECK(out.find("FF") != string::npos);

    delete c;
    cout << "[OK] Kural 4: durum makinesi ve not hesabi" << endl;
}

static void testPassFailPolicy() {
    Instructor ins(2001, "Dr. Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    Student s1(1001, "Ali Kaya", "akaya", "1");
    Student s2(1002, "Ayse Demir", "ademir", "2");
    Student s3(1003, "Mehmet Can", "mcan", "3");

    Course c(103, "Muhendislik Etigi", 2, 10, &ins, new PassFailGrading());
    c.addAssessment(new Homework("Odev", 40.0, 10.0));
    c.addAssessment(new Project("Proje", 60.0, 10.0));
    c.setPolicy(new PassFailGrading());           // Open'da degistirilebilir
    expectThrow<ValidationException>([&] { c.setPolicy(nullptr); });

    c.enroll(&s1);
    c.enroll(&s2);
    c.enroll(&s3);
    c.startGrading();
    c.enterScore(1001, 0, 10.0);  // 40
    c.enterScore(1001, 1, 110.0); // 66 -> 106 -> 100'e indirilir
    c.enterScore(1002, 0, 5.0);   // 20
    c.enterScore(1002, 1, 50.0);  // 30 -> 50
    // 1003 hic not almadi -> 0
    c.finalizeGrades();

    CHECK(isClose(c.getEnrollment(1001).getAverage(), 100.0));
    CHECK(c.getEnrollment(1001).getLetterGrade() == "YT");
    CHECK(isClose(c.getEnrollment(1002).getAverage(), 50.0));
    CHECK(c.getEnrollment(1002).getLetterGrade() == "YZ");
    CHECK(isClose(c.getEnrollment(1003).getAverage(), 0.0));
    CHECK(c.getEnrollment(1003).getLetterGrade() == "YZ");

    cout << "[OK] PassFailGrading ile kesinlestirme" << endl;
}

// ======================================================================
// WP-10: Department
// ======================================================================
static void testDepartment() {
    Department dept("Bilgisayar Muhendisligi");
    CHECK(dept.getName() == "Bilgisayar Muhendisligi");
    expectThrow<ValidationException>([] { Department bad(""); });

    Instructor* ins1 = new Instructor(2001, "Dr. Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    Instructor* ins2 = new Instructor(2002, "Prof. Dr. Ahmet Sahin", "asahin", "pass", "Prof. Dr.");
    Student* ali = new Student(1001, "Ali Kaya", "akaya", "12345", 10);
    Student* ayse = new Student(1002, "Ayse Demir", "ademir", "abc", 30);
    dept.addUser(ins1);
    dept.addUser(ins2);
    dept.addUser(ali);
    dept.addUser(ayse);
    expectThrow<ValidationException>([&] {
        dept.addUser(new Student(1001, "Kopya", "kopya", "x"));   // ayni ID
    });
    CHECK(dept.getUsers().size() == 4);

    // login
    CHECK(dept.login("akaya", "12345") == ali);
    CHECK(dept.login("ayilmaz", "pass") == ins1);
    expectThrow<AuthException>([&] { dept.login("akaya", "yanlis"); });
    expectThrow<AuthException>([&] { dept.login("yok", "yok"); });

    // Dersler
    dept.addCourse(new Course(101, "OOP I", 4, 40, ins1));
    dept.addCourse(new Course(102, "Veri Yapilari", 4, 1, ins1));
    dept.addCourse(new Course(103, "Ayrik Matematik", 3, 40, ins2));
    dept.addCourse(new Course(104, "Etik", 2, 40, ins2, new PassFailGrading()));
    expectThrow<ValidationException>([&] {
        dept.addCourse(new Course(101, "Kopya", 3, 10, ins1));   // ayni ID
    });
    CHECK(dept.getCourses().size() == 4);
    CHECK(dept.findCourse(103)->getName() == "Ayrik Matematik");
    expectThrow<NotFoundException>([&] { dept.findCourse(999); });

    // Kural 2: kredi siniri (Ali maxCredits = 10)
    dept.enroll(ali, 101);                 // 4
    dept.enroll(ali, 102);                 // 8
    CHECK(dept.totalCredits(1001) == 8);
    expectThrow<CourseRuleException>([&] { dept.enroll(ali, 103); });   // 11 > 10
    CHECK(dept.totalCredits(1001) == 8);
    CHECK(!dept.findCourse(103)->isEnrolled(1001));
    dept.enroll(ali, 104);                 // 10 = sinir
    CHECK(dept.totalCredits(1001) == 10);

    // Birakinca kredi geri gelir
    dept.drop(1001, 104);
    CHECK(dept.totalCredits(1001) == 8);
    expectThrow<NotFoundException>([&] { dept.drop(1001, 104); });

    // Tekrar kayit kredi degil, tekrar kayit hatasi verir
    expectThrow<CourseRuleException>([&] { dept.enroll(ali, 101); });

    // Kapasite (102 kapasitesi 1, Ali dolu)
    expectThrow<CourseRuleException>([&] { dept.enroll(ayse, 102); });
    expectThrow<NotFoundException>([&] { dept.enroll(ayse, 999); });
    expectThrow<ValidationException>([&] { dept.enroll(nullptr, 101); });

    // Open olmayan derse kayit: durum hatasi
    Course* c103 = dept.findCourse(103);
    c103->addAssessment(new Exam("Final", 100.0));
    c103->startGrading();
    expectThrow<CourseRuleException>([&] { dept.enroll(ayse, 103); });

    // Sorgular
    CHECK(dept.coursesOfStudent(1001).size() == 2);
    CHECK(dept.coursesOfStudent(1002).empty());
    CHECK(dept.coursesOfInstructor(ins1).size() == 2);
    CHECK(dept.coursesOfInstructor(ins2).size() == 2);

    ostringstream os;
    dept.printCourses(os);
    CHECK(os.str().find("OOP I") != string::npos);
    CHECK(os.str().find("Dr. Ayse Yilmaz") != string::npos);

    // Tum hatalar ortak SystemException tabanindan yakalanabilir (Menu icin).
    expectThrow<SystemException>([&] { dept.enroll(ali, 103); });
    expectThrow<SystemException>([&] { dept.findCourse(999); });
    expectThrow<SystemException>([&] { dept.login("yok", "yok"); });

    // Department kapsamdan cikinca tum kullanici ve dersleri siler.
    cout << "[OK] Department (WP-10): login, findCourse, kredi siniri" << endl;
}

// Zaten sahip olunan nesne tekrar verilirse silinmemeli (cift silme olmaz).
static void testSameObjectTwice() {
    Department dept("Bilgisayar Muhendisligi");
    Instructor* ins = new Instructor(2001, "Dr. Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    dept.addUser(ins);
    expectThrow<ValidationException>([&] { dept.addUser(ins); });
    CHECK(dept.getUsers().size() == 1);
    CHECK(ins->getID() == 2001);

    Course* c = new Course(101, "OOP I", 4, 10, ins);
    dept.addCourse(c);
    expectThrow<ValidationException>([&] { dept.addCourse(c); });
    CHECK(dept.getCourses().size() == 1);

    Exam* fin = new Exam("Final", 50.0);
    c->addAssessment(fin);
    expectThrow<ValidationException>([&] { c->addAssessment(fin); });
    CHECK(c->getAssessments().size() == 1);

    c->addAssessment(new Exam("Midterm", 50.0));
    c->startGrading();
    expectThrow<CourseRuleException>([&] { c->setPolicy(c->getPolicy()); });
    CHECK(c->getPolicy() != nullptr);

    cout << "[OK] Ayni nesnenin tekrar verilmesi" << endl;
}

int main() {
    cout << "=== WP-11 Unit Tests: Enrollment / Course / Department ===" << endl;

    testEnrollment();
    testCourseConstruction();
    testRule1CapacityAndDuplicate();
    testRule3Weights();
    testRule4StateMachine();
    testPassFailPolicy();
    testDepartment();
    testSameObjectTwice();

    cout << "Tum testler basarili (" << passedChecks << " kontrol)." << endl;
    return 0;
}
