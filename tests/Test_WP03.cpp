/*
 * 21/12/2026
 * Written by Omurhan Isler
 * Description: Unit tests for WP-01 (CourseStatus, Exceptions, Templates),
 *              WP-02 (User, Student, Instructor), and
 *              WP-03 (MainMenu, StudentMenu, InstructorMenu).
 */

#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Assessment.h"
#include "Course.h"
#include "CourseStatus.h"
#include "Department.h"
#include "Enrollment.h"
#include "Exam.h"
#include "Exceptions.h"
#include "Homework.h"
#include "Instructor.h"
#include "InstructorMenu.h"
#include "LetterGrading.h"
#include "MainMenu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"
#include "StudentMenu.h"
#include "Templates.h"
#include "User.h"

namespace {

int passedChecks = 0;

bool isClose(double a, double b) {
    return std::fabs(a - b) < 1e-6;
}

#define CHECK(cond) do { assert(cond); ++passedChecks; } while (0)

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

// RAII helper to redirect std::cin and std::cout during menu action tests.
class StdIORedirect {
private:
    std::istringstream inStream;
    std::ostringstream outStream;
    std::streambuf* oldIn;
    std::streambuf* oldOut;

public:
    explicit StdIORedirect(const std::string& input = "")
        : inStream(input),
          oldIn(std::cin.rdbuf(inStream.rdbuf())),
          oldOut(std::cout.rdbuf(outStream.rdbuf())) {
        std::cin.clear();
    }

    ~StdIORedirect() {
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
        std::cin.clear();
    }

    std::string output() const {
        return outStream.str();
    }
};

// Test harnesses exposing protected Menu hooks without modifying production headers.
class TestableMainMenu : public MainMenu {
public:
    using MainMenu::MainMenu;
    using MainMenu::getTitle;
    using MainMenu::getOptions;
    using MainMenu::handleChoice;
    using MainMenu::onBack;
};

class TestableStudentMenu : public StudentMenu {
public:
    using StudentMenu::StudentMenu;
    using StudentMenu::getTitle;
    using StudentMenu::getOptions;
    using StudentMenu::handleChoice;
};

class TestableInstructorMenu : public InstructorMenu {
public:
    using InstructorMenu::InstructorMenu;
    using InstructorMenu::getTitle;
    using InstructorMenu::getOptions;
    using InstructorMenu::handleChoice;
};

// ======================================================================
// WP-01: CourseStatus, Exceptions, Templates
// ======================================================================
void testWP01() {
    CHECK(toString(CourseStatus::Open) == "Open");
    CHECK(toString(CourseStatus::Grading) == "Grading");
    CHECK(toString(CourseStatus::Finalized) == "Finalized");

    // Exception hiyerarsisi: hepsi SystemException ve std::runtime_error turevi olmali
    expectThrow<SystemException>([] { throw AuthException("auth"); });
    expectThrow<SystemException>([] { throw ValidationException("val"); });
    expectThrow<SystemException>([] { throw CourseRuleException("rule"); });
    expectThrow<SystemException>([] { throw NotFoundException("nf"); });
    expectThrow<std::runtime_error>([] { throw AuthException("auth"); });

    // Templates: findByID, containsID, printAll (nullptr guvenligi dahil)
    Student s1(1001, "Ali Kaya", "akaya", "1234", 20);
    Student s2(1002, "Zeynep Arslan", "zarslan", "1234", 25);
    std::vector<User*> users = { nullptr, &s1, &s2 };

    CHECK(findByID(users, 1001) == &s1);
    CHECK(findByID(users, 1002) == &s2);
    CHECK(findByID(users, 9999) == nullptr);
    CHECK(containsID(users, 1001));
    CHECK(!containsID(users, 9999));

    std::ostringstream oss;
    printAll(users, oss);
    CHECK(oss.str().find("Ali Kaya") != std::string::npos);
    CHECK(oss.str().find("Zeynep Arslan") != std::string::npos);

    std::cout << "[OK] WP-01: CourseStatus, Exceptions, Templates" << std::endl;
}

// ======================================================================
// WP-02: User, Student, Instructor
// ======================================================================
void testWP02() {
    // Gecersiz parametreler ValidationException firlatmali
    expectThrow<ValidationException>([] { Student(0, "Ali", "akaya", "1234"); });
    expectThrow<ValidationException>([] { Student(-5, "Ali", "akaya", "1234"); });
    expectThrow<ValidationException>([] { Student(1001, "", "akaya", "1234"); });
    expectThrow<ValidationException>([] { Student(1001, "Ali", "", "1234"); });
    expectThrow<ValidationException>([] { Student(1001, "Ali", "akaya", ""); });
    expectThrow<ValidationException>([] { Student(1001, "Ali", "akaya", "1234", 0); });
    expectThrow<ValidationException>([] { Student(1001, "Ali", "akaya", "1234", -10); });
    expectThrow<ValidationException>([] { Instructor(2001, "Ayse", "ayilmaz", "1234", ""); });

    Student s(1001, "Ali Kaya", "akaya", "secret");
    CHECK(s.getID() == 1001);
    CHECK(s.getName() == "Ali Kaya");
    CHECK(s.getUsername() == "akaya");
    CHECK(s.getRole() == "Student");
    CHECK(s.getMaxCredits() == 30);
    CHECK(s.checkAccount("akaya", "secret"));
    CHECK(!s.checkAccount("akaya", "wrong"));
    CHECK(!s.checkAccount("other", "secret"));

    s.setMaxCredits(24);
    CHECK(s.getMaxCredits() == 24);
    expectThrow<ValidationException>([&] { s.setMaxCredits(0); });
    CHECK(s.getMaxCredits() == 24);

    Instructor ins(2001, "Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    CHECK(ins.getID() == 2001);
    CHECK(ins.getRole() == "Instructor");
    CHECK(ins.getTitle() == "Dr.");
    ins.setTitle("Prof. Dr.");
    CHECK(ins.getTitle() == "Prof. Dr.");
    expectThrow<ValidationException>([&] { ins.setTitle(""); });
    CHECK(ins.getTitle() == "Prof. Dr.");

    // Polimorfizm (User* uzerinden)
    User* u1 = &s;
    User* u2 = &ins;
    CHECK(u1->getRole() == "Student");
    CHECK(u2->getRole() == "Instructor");

    std::ostringstream oss1, oss2;
    u1->printProperties(oss1);
    u2->printProperties(oss2);
    CHECK(oss1.str().find("Max Credits: 24") != std::string::npos);
    CHECK(oss2.str().find("Title: Prof. Dr.") != std::string::npos);

    std::cout << "[OK] WP-02: User, Student, Instructor" << std::endl;
}

// ======================================================================
// WP-03a: MainMenu
// ======================================================================
void testMainMenu() {
    Department dept("Bilgisayar Mühendisliği");
    TestableMainMenu menu(dept);

    CHECK(menu.getTitle().find("Bilgisayar Mühendisliği") != std::string::npos);
    CHECK(menu.getTitle().find("Ana Menü") != std::string::npos);
    CHECK(menu.getOptions().size() == 3);

    // onBack() ana menude kazara cikis yapmamali (hata firlatmaz)
    menu.onBack();

    // Ders yokken listCourses()
    {
        StdIORedirect io;
        menu.handleChoice(1);
        CHECK(io.output().find("Erişilebilir ders yok.") != std::string::npos);
    }

    // Ders eklendikten sonra listCourses()
    Instructor* ins = new Instructor(2001, "Ayse Yilmaz", "ayilmaz", "1234", "Dr.");
    dept.addUser(ins);
    dept.addCourse(new Course(101, "OOP I", 4, 30, ins));

    {
        StdIORedirect io;
        menu.handleChoice(1);
        CHECK(io.output().find("101") != std::string::npos);
        CHECK(io.output().find("OOP I") != std::string::npos);
    }

    // Hatali giris AuthException firlatmali
    {
        StdIORedirect io("ayilmaz\nyanlis_sifre\n");
        expectThrow<AuthException>([&] { menu.handleChoice(0); });
    }

    // Cikis secenegi
    menu.handleChoice(2);

    std::cout << "[OK] WP-03a: MainMenu" << std::endl;
}

// ======================================================================
// WP-03b: StudentMenu
// ======================================================================
void testStudentMenu() {
    Department dept("Bilgisayar Mühendisliği");
    Instructor* ins = new Instructor(2001, "Ayse Yilmaz", "ayilmaz", "1234", "Dr.");
    Student* stu = new Student(1001, "Ali Kaya", "akaya", "1234", 10);
    dept.addUser(ins);
    dept.addUser(stu);

    Course* c1 = new Course(101, "OOP I", 4, 20, ins);
    c1->addAssessment(new Exam("Vize", 40.0));
    c1->addAssessment(new Exam("Final", 60.0, 40.0));
    Course* c2 = new Course(102, "Veri Yapilari", 5, 20, ins);
    Course* c3 = new Course(103, "Algoritmalar", 4, 20, ins);
    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.addCourse(c3);

    TestableStudentMenu menu(*stu, dept);
    CHECK(menu.getOptions().size() == 6);
    CHECK(menu.getTitle().find("Ali Kaya") != std::string::npos);
    CHECK(menu.getTitle().find("0/10") != std::string::npos);

    // 0: Tum dersleri listele
    {
        StdIORedirect io;
        menu.handleChoice(0);
        CHECK(io.output().find("OOP I") != std::string::npos);
        CHECK(io.output().find("0/10") != std::string::npos);
    }

    // 1: Derse kayit ol — iptal (0)
    {
        StdIORedirect io("0\n");
        menu.handleChoice(1);
        CHECK(dept.totalCredits(1001) == 0);
    }

    // 1: Gecersiz metin sonrasi gecerli ders ID (readInput<int> kurtarma testi)
    {
        StdIORedirect io("abc\n101\n");
        menu.handleChoice(1);
        CHECK(c1->isEnrolled(1001));
        CHECK(dept.totalCredits(1001) == 4);
        CHECK(menu.getTitle().find("4/10") != std::string::npos);
    }

    // 1: Ayni derse tekrar kayit -> CourseRuleException
    {
        StdIORedirect io("101\n");
        expectThrow<CourseRuleException>([&] { menu.handleChoice(1); });
    }

    // 1: 102'ye kayit (4+5=9 <= 10), sonra 103'e kayit (9+4=13 > 10 -> CourseRuleException)
    {
        StdIORedirect io("102\n");
        menu.handleChoice(1);
        CHECK(dept.totalCredits(1001) == 9);
    }
    {
        StdIORedirect io("103\n");
        expectThrow<CourseRuleException>([&] { menu.handleChoice(1); });
        CHECK(dept.totalCredits(1001) == 9);
    }

    // 2: Dersten cik — iptal (0) ve sonra 102'yi birakma
    {
        StdIORedirect io("0\n");
        menu.handleChoice(2);
        CHECK(c2->isEnrolled(1001));
    }
    {
        StdIORedirect io("102\n");
        menu.handleChoice(2);
        CHECK(!c2->isEnrolled(1001));
        CHECK(dept.totalCredits(1001) == 4);
    }
    {
        StdIORedirect io("103\n");
        expectThrow<NotFoundException>([&] { menu.handleChoice(2); });
    }

    // 3: Derslerim ve notlarim (kesinlesmeden once)
    {
        StdIORedirect io;
        menu.handleChoice(3);
        CHECK(io.output().find("OOP I") != std::string::npos);
        CHECK(io.output().find("Vize") != std::string::npos);
        CHECK(io.output().find("Henüz kesinleşmedi") != std::string::npos);
    }

    // Ders notlandirilip kesinlestirildikten sonra ortalama ve harf notu gorunmeli
    c1->startGrading();
    c1->enterScore(1001, 0, 80.0);
    c1->enterScore(1001, 1, 90.0);
    c1->finalizeGrades();

    {
        StdIORedirect io;
        menu.handleChoice(3);
        CHECK(io.output().find("86.00") != std::string::npos);
        CHECK(io.output().find("BA") != std::string::npos);
    }

    // 4: Bilgilerimi goster
    {
        StdIORedirect io;
        menu.handleChoice(4);
        CHECK(io.output().find("1001") != std::string::npos);
        CHECK(io.output().find("Ali Kaya") != std::string::npos);
        CHECK(io.output().find("akaya") != std::string::npos);
        CHECK(io.output().find("Student") != std::string::npos);
        CHECK(io.output().find("Max Credits: 10") != std::string::npos);
        CHECK(io.output().find("4/10") != std::string::npos);
    }

    menu.handleChoice(5); // Oturumu kapat
    std::cout << "[OK] WP-03b: StudentMenu" << std::endl;
}

// ======================================================================
// WP-03c: InstructorMenu
// ======================================================================
void testInstructorMenu() {
    Department dept("Bilgisayar Mühendisliği");
    Instructor* ins1 = new Instructor(2001, "Ayse Yilmaz", "ayilmaz", "1234", "Dr.");
    Instructor* ins2 = new Instructor(2002, "Mehmet Demir", "mdemir", "1234", "Prof. Dr.");
    Instructor* insEmpty = new Instructor(2003, "Can Kaya", "ckaya", "1234", "Ars. Gor.");
    Student* stu = new Student(1001, "Ali Kaya", "akaya", "1234", 20);
    dept.addUser(ins1);
    dept.addUser(ins2);
    dept.addUser(insEmpty);
    dept.addUser(stu);

    Course* c1 = new Course(101, "OOP I", 4, 20, ins1, new LetterGrading());
    Course* c2 = new Course(102, "Yazilim Muh.", 4, 20, ins2, new LetterGrading());
    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.enroll(stu, 101);

    TestableInstructorMenu menu(*ins1, dept);
    CHECK(menu.getOptions().size() == 9);
    CHECK(menu.getTitle().find("Dr. Ayse Yilmaz") != std::string::npos);

    // Dersi olmayan hoca icin showMyCourses
    {
        TestableInstructorMenu emptyMenu(*insEmpty, dept);
        StdIORedirect io;
        emptyMenu.handleChoice(0);
        CHECK(io.output().find("Sorumlu olduğunuz ders bulunmamaktadır") != std::string::npos);
    }

    // 0: Derslerimi listele
    {
        StdIORedirect io;
        menu.handleChoice(0);
        CHECK(io.output().find("OOP I") != std::string::npos);
        CHECK(io.output().find("Yazilim Muh.") == std::string::npos);
    }

    // Baska hocanin dersini secmeye calismak -> NotFoundException
    {
        StdIORedirect io("102\n");
        expectThrow<NotFoundException>([&] { menu.handleChoice(3); });
    }

    // Ders seciminde 0 ile iptal
    {
        StdIORedirect io("0\n");
        menu.handleChoice(1);
        CHECK(io.output().find("İşlem iptal edildi") != std::string::npos);
    }

    // 1: Degerlendirme ekle (Exam %40, Homework %30, Project %30 -> toplam %100)
    {
        StdIORedirect io("101\n1\nVize\n40\n0\n");
        menu.handleChoice(1);
        CHECK(c1->getAssessments().size() == 1);
        CHECK(isClose(c1->getTotalWeight(), 40.0));
    }
    {
        StdIORedirect io("101\n2\nOdev 1\n30\n50\n");
        menu.handleChoice(1);
        CHECK(c1->getAssessments().size() == 2);
        CHECK(isClose(c1->getTotalWeight(), 70.0));
    }
    {
        // Toplam 100'u asan ekleme -> CourseRuleException
        StdIORedirect io("101\n1\nFazla\n40\n0\n");
        expectThrow<CourseRuleException>([&] { menu.handleChoice(1); });
        CHECK(c1->getAssessments().size() == 2);
    }
    {
        // Gecersiz degerlendirme turu -> ValidationException
        StdIORedirect io("101\n9\n");
        expectThrow<ValidationException>([&] { menu.handleChoice(1); });
    }
    {
        // Agirlik 100 olmadan notlandirma baslatilamaz -> CourseRuleException
        StdIORedirect io("101\n");
        expectThrow<CourseRuleException>([&] { menu.handleChoice(3); });
    }
    {
        // Project %30 (bonus 10) ekle -> toplam %100
        StdIORedirect io("101\n3\nProje\n30\n10\n");
        menu.handleChoice(1);
        CHECK(c1->getAssessments().size() == 3);
        CHECK(isClose(c1->getTotalWeight(), 100.0));
    }

    // 2: Politika degistir (PassFail -> tekrar LetterGrading)
    {
        StdIORedirect io("101\n2\n");
        menu.handleChoice(2);
        CHECK(c1->getPolicy()->letterFor(75.0, true) == "YT");
        CHECK(c1->getPolicy()->letterFor(55.0, true) == "YZ");
    }
    {
        StdIORedirect io("101\n1\n");
        menu.handleChoice(2);
        CHECK(c1->getPolicy()->letterFor(75.0, true) == "CB");
    }
    {
        StdIORedirect io("101\n5\n");
        expectThrow<ValidationException>([&] { menu.handleChoice(2); });
    }

    // Open durumundayken not girisi -> CourseRuleException
    {
        StdIORedirect io("101\n");
        expectThrow<CourseRuleException>([&] { menu.handleChoice(4); });
    }

    // 3: Notlandirmayi baslat (Open -> Grading)
    {
        StdIORedirect io("101\n");
        menu.handleChoice(3);
        CHECK(c1->getStatus() == CourseStatus::Grading);
    }

    // Grading durumundayken degerlendirme ekleme / politika degistirme -> CourseRuleException
    {
        StdIORedirect io("101\n");
        expectThrow<CourseRuleException>([&] { menu.handleChoice(1); });
    }
    {
        StdIORedirect io("101\n");
        expectThrow<CourseRuleException>([&] { menu.handleChoice(2); });
    }

    // 4: Not gir (Vize: 80/100 -> 32, Odev 1: 40/50 -> 24, Proje: 100/110 -> 30 => toplam 86)
    {
        StdIORedirect io("101\n1001\n0\n80\n");
        menu.handleChoice(4);
        CHECK(isClose(c1->getEnrollment(1001).getScore(0), 80.0));
    }
    {
        StdIORedirect io("101\n1001\n1\n40\n");
        menu.handleChoice(4);
        CHECK(isClose(c1->getEnrollment(1001).getScore(1), 40.0));
    }
    {
        StdIORedirect io("101\n1001\n2\n100\n");
        menu.handleChoice(4);
        CHECK(isClose(c1->getEnrollment(1001).getScore(2), 100.0));
    }
    {
        // Gecersiz puan (> maxScore) -> std::out_of_range
        StdIORedirect io("101\n1001\n1\n60\n");
        expectThrow<std::out_of_range>([&] { menu.handleChoice(4); });
    }

    // 5: Notlari kesinlestir (Grading -> Finalized)
    {
        StdIORedirect io("101\n");
        menu.handleChoice(5);
        CHECK(c1->getStatus() == CourseStatus::Finalized);
        CHECK(isClose(c1->getEnrollment(1001).getAverage(), 86.0));
        CHECK(c1->getEnrollment(1001).getLetterGrade() == "BA");
        CHECK(io.output().find("86.00") != std::string::npos);
    }

    // 6: Not listesini goruntule
    {
        StdIORedirect io("101\n");
        menu.handleChoice(6);
        CHECK(io.output().find("Ali Kaya") != std::string::npos);
        CHECK(io.output().find("BA") != std::string::npos);
    }

    // 7: Bilgilerimi goster
    {
        StdIORedirect io;
        menu.handleChoice(7);
        CHECK(io.output().find("2001") != std::string::npos);
        CHECK(io.output().find("Dr.") != std::string::npos);
        CHECK(io.output().find("Ayse Yilmaz") != std::string::npos);
        CHECK(io.output().find("ayilmaz") != std::string::npos);
        CHECK(io.output().find("Instructor") != std::string::npos);
        CHECK(io.output().find("Sorumlu Olduğu Ders Sayısı: 1") != std::string::npos);
    }

    menu.handleChoice(8); // Oturumu kapat
    std::cout << "[OK] WP-03c: InstructorMenu" << std::endl;
}

} // namespace

int main() {
    std::cout << "=== WP-01 / WP-02 / WP-03 Unit Tests ===" << std::endl;

    testWP01();
    testWP02();
    testMainMenu();
    testStudentMenu();
    testInstructorMenu();

    std::cout << "Tum testler basarili (" << passedChecks << " kontrol)." << std::endl;
    return 0;
}
