/**
 * @file    test_core.cpp
 * @author  Nazli Humbatova
 * @date    20.12.2026
 * @brief   WP-11 (Kural 1.b): Enrollment, Course ve Department cekirdek
 *          siniflarinin ve 4 temel is kuralinin test surucusu.
 *
 * Test edilen senaryolar:
 *  - Enrollment: girilmemis not = 0, ortalama <= 100, 2 ondalik yuvarlama,
 *    Homework maxScore / Project bonus / Exam baraji
 *  - Kural 1: kapasite dolunca ve ayni ogrenci ikinci kez kaydolunca red
 *  - Kural 2: ogrenciye ozel maxCredits asiminda red, totalCredits() dogrulugu
 *  - Kural 3: toplam agirlik > 100 reddi, agirlik != 100 ve policy == nullptr
 *    iken startGrading() reddi
 *  - Kural 4: Open -> Grading -> Finalized disindaki tum yasak islemlerin reddi
 *  - Reddedilen HER islemden sonra durum / kayit / not verisinin degismedigi
 *  - Department::login, findCourse, printGradeList bicimi
 *
 * Program tum testler gecerse 0, en az biri basarisizsa 1 dondurur.
 */
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Assessment.h"
#include "Course.h"
#include "Department.h"
#include "Enrollment.h"
#include "Exceptions.h"
#include "GradingPolicy.h"
#include "User.h"

// ------------------------------------------------------------------
// Basit test altyapisi (yalnizca standart kutuphane)
// ------------------------------------------------------------------
static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (cond) { ++g_passed; }                                                \
        else { ++g_failed;                                                       \
               std::cerr << "  [FAIL] " << __FILE__ << ":" << __LINE__           \
                         << "  " #cond "\n"; }                                   \
    } while (0)

#define CHECK_THROWS(expr, ExType)                                               \
    do {                                                                         \
        bool caught_ = false;                                                    \
        try { expr; } catch (const ExType&) { caught_ = true; } catch (...) {}   \
        if (caught_) { ++g_passed; }                                             \
        else { ++g_failed;                                                       \
               std::cerr << "  [FAIL] " << __FILE__ << ":" << __LINE__           \
                         << "  beklenen " #ExType " firlatilmadi: " #expr "\n"; } \
    } while (0)

#define CHECK_NOTHROW(expr)                                                      \
    do {                                                                         \
        try { expr; ++g_passed; }                                                \
        catch (const std::exception& ex_) { ++g_failed;                          \
            std::cerr << "  [FAIL] " << __FILE__ << ":" << __LINE__              \
                      << "  beklenmeyen hata: " << ex_.what() << "\n"; }          \
    } while (0)

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }
static bool contains(const std::string& t, const std::string& p) { return t.find(p) != std::string::npos; }
static void section(const std::string& title) { std::cout << "\n--- " << title << " ---\n"; }

// ------------------------------------------------------------------
// Dersin tum verisinin anlik goruntusu: reddedilen islemden once ve sonra
// karsilastirilarak "hicbir veri degismedi" kosulu dogrulanir.
// ------------------------------------------------------------------
struct CourseSnapshot {
    CourseStatus status;
    std::size_t assessmentCount;
    double totalWeight;
    const GradingPolicy* policy;
    const Instructor* instructor;
    std::vector<int> studentIDs;
    std::vector<std::vector<double>> scores;
    std::vector<double> averages;
    std::vector<std::string> letters;

    explicit CourseSnapshot(const Course& c)
        : status(c.getStatus()), assessmentCount(c.getAssessments().size()),
          totalWeight(c.getTotalWeight()), policy(c.getPolicy()),
          instructor(c.getInstructor()) {
        for (const Enrollment& e : c.getEnrollments()) {
            studentIDs.push_back(e.getStudentID());
            scores.push_back(e.getScores());
            averages.push_back(e.getAverage());
            letters.push_back(e.getLetterGrade());
        }
    }

    bool operator==(const CourseSnapshot& o) const {
        return status == o.status && assessmentCount == o.assessmentCount &&
               near(totalWeight, o.totalWeight) && policy == o.policy &&
               instructor == o.instructor && studentIDs == o.studentIDs &&
               scores == o.scores && averages == o.averages && letters == o.letters;
    }
};

/// Islem reddedilmeli (ExType) VE ders verisi aynen kalmali.
#define CHECK_REJECTED_UNCHANGED(course, expr, ExType)                           \
    do {                                                                         \
        CourseSnapshot before_(course);                                          \
        CHECK_THROWS(expr, ExType);                                              \
        CHECK(CourseSnapshot(course) == before_);                                \
    } while (0)

/// Belirli bir ortalamada bilerek hata firlatan politika (atomik finalize testi).
class FailingPolicy : public GradingPolicy {
public:
    std::string letterFor(double average, bool) const override {
        if (average < 50.0) throw CourseRuleException("Test: politika hatasi");
        return "OK";
    }
    std::string getName() const override { return "FailingPolicy"; }
};

// ------------------------------------------------------------------
// Enrollment birim testleri
// ------------------------------------------------------------------
static void testEnrollment() {
    section("Enrollment (WP-08)");
    Student s(1001, "ali", "1", "Ali Yilmaz");
    Exam midterm("Vize", 40, 0);
    Exam final_("Final", 60, 0);
    std::vector<Assessment*> two{&midterm, &final_};

    CHECK_THROWS(Enrollment(nullptr, 2), ValidationException);

    Enrollment e(&s, 2);
    CHECK(e.getStudent() == &s);
    CHECK(e.getStudentID() == 1001);
    CHECK(e.getScoreCount() == 2);
    CHECK(near(e.getScore(0), 0.0) && near(e.getScore(1), 0.0));   // baslangicta 0
    CHECK(e.getLetterGrade() == "-");

    // Gecersiz indeks: hata ve veri degismez
    CHECK_THROWS(e.setScore(2, 50), ValidationException);
    CHECK_THROWS(e.setScore(-1, 50), ValidationException);
    CHECK(near(e.getScore(0), 0.0) && near(e.getScore(1), 0.0));

    // Girilmemis not 0 sayilir: yalnizca vize = 80 -> 80*0.4 = 32
    e.setScore(0, 80);
    CHECK(near(e.calculateAverage(two), 32.0));
    CHECK(near(e.getAverage(), 32.0));

    // Not vektoru degerlendirmelerden kisaysa eksikler 0 sayilir
    Enrollment shortE(&s, 1);
    shortE.setScore(0, 100);
    CHECK(near(shortE.calculateAverage(two), 40.0));

    // Iki ondaliga yuvarlama: 77.777*0.4 + 0 = 31.1108 -> 31.11
    Enrollment r(&s, 2);
    r.setScore(0, 77.777);
    CHECK(near(r.calculateAverage(two), 31.11));

    // Homework: 0..maxScore, katki = score/maxScore*weight
    Homework hw("Odev", 20, 10);
    Project pr("Proje", 80, 30);
    std::vector<Assessment*> hp{&hw, &pr};
    Enrollment b(&s, 2);
    b.setScore(0, 10);      // 10/10*20 = 20
    b.setScore(1, 130);     // 130*0.8 = 104 -> toplam 124 -> 100'e kirpilir
    CHECK(near(b.calculateAverage(hp), 100.0));

    // Exam baraji: isPassing / passesAll
    Exam withMin("Final", 60, 50);
    std::vector<Assessment*> wm{&midterm, &withMin};
    Enrollment p(&s, 2);
    p.setScore(0, 100);
    p.setScore(1, 49.99);
    CHECK(!p.passesAll(wm));
    p.setScore(1, 50);
    CHECK(p.passesAll(wm));

    CHECK_THROWS(e.setLetterGrade(""), ValidationException);
    e.setLetterGrade("BB");
    CHECK(e.getLetterGrade() == "BB");
}

// ------------------------------------------------------------------
// Kural 1: kapasite ve tekil kayit
// ------------------------------------------------------------------
static void testRule1() {
    section("Kural 1: kapasite ve tekil kayit");
    Student a(1, "a", "x", "A"), b(2, "b", "x", "B"), c(3, "c", "x", "C");
    Course course(101, "OOP", 3, 2);

    CHECK_NOTHROW(course.enroll(&a));
    CHECK(course.isEnrolled(1));
    CHECK_REJECTED_UNCHANGED(course, course.enroll(&a), CourseRuleException);   // ikinci kez
    CHECK_NOTHROW(course.enroll(&b));
    CHECK(course.getEnrollmentCount() == 2);
    CHECK_REJECTED_UNCHANGED(course, course.enroll(&c), CourseRuleException);   // kapasite dolu
    CHECK(!course.isEnrolled(3));
    CHECK_REJECTED_UNCHANGED(course, course.enroll(nullptr), ValidationException);

    // drop sonrasi yer acilir
    CHECK_REJECTED_UNCHANGED(course, course.drop(99), NotFoundException);
    CHECK_NOTHROW(course.drop(1));
    CHECK(!course.isEnrolled(1));
    CHECK_NOTHROW(course.enroll(&c));
    CHECK(course.getEnrollmentCount() == 2);
}

// ------------------------------------------------------------------
// Kural 2: kredi siniri (Department)
// ------------------------------------------------------------------
static void testRule2() {
    section("Kural 2: maxCredits ve totalCredits");
    Department dept("Bilgisayar Muhendisligi");
    auto* limited = new Student(1, "kisitli", "x", "Kisitli Ogrenci", 6);
    auto* normal = new Student(2, "normal", "x", "Normal Ogrenci", 30);
    auto* outsider = new Student(3, "disari", "x", "Bolum Disi", 30);
    dept.addUser(limited);
    dept.addUser(normal);
    dept.addCourse(new Course(101, "OOP", 4, 10));
    dept.addCourse(new Course(102, "Veri Yapilari", 3, 10));
    dept.addCourse(new Course(103, "Mantik", 2, 10));
    Course* c101 = dept.findCourse(101);
    Course* c102 = dept.findCourse(102);
    Course* c103 = dept.findCourse(103);

    CHECK(dept.totalCredits(1) == 0);
    CHECK_NOTHROW(dept.enroll(limited, 101));       // 4 <= 6
    CHECK(dept.totalCredits(1) == 4);

    // 4 + 3 = 7 > 6: red, hicbir ders degismez
    CourseSnapshot s102(*c102);
    CHECK_THROWS(dept.enroll(limited, 102), CourseRuleException);
    CHECK(CourseSnapshot(*c102) == s102);
    CHECK(!c102->isEnrolled(1));
    CHECK(dept.totalCredits(1) == 4);

    CHECK_NOTHROW(dept.enroll(limited, 103));       // 4 + 2 = 6 <= 6 (sinirda kabul)
    CHECK(dept.totalCredits(1) == 6);

    // Ayni dersler ayni kredilerle, farkli limitli ogrenciye serbest
    CHECK_NOTHROW(dept.enroll(normal, 101));
    CHECK_NOTHROW(dept.enroll(normal, 102));
    CHECK_NOTHROW(dept.enroll(normal, 103));
    CHECK(dept.totalCredits(2) == 9);

    // Ayni derse ikinci kayit Department uzerinden de reddedilir
    CHECK_THROWS(dept.enroll(normal, 101), CourseRuleException);
    CHECK(dept.totalCredits(2) == 9);

    // Olmayan ders, nullptr, bolume ekli olmayan ogrenci
    CHECK_THROWS(dept.enroll(normal, 999), NotFoundException);
    CHECK_THROWS(dept.enroll(nullptr, 101), ValidationException);
    CHECK_THROWS(dept.enroll(outsider, 101), NotFoundException);
    CHECK(c101->getEnrollmentCount() == 2);
    CHECK(c103->getEnrollmentCount() == 2);

    // Limit sonradan dusurulurse yeni kayit yapilamaz
    normal->setMaxCredits(9);
    dept.addCourse(new Course(104, "Seminer", 1, 10));
    CHECK_THROWS(dept.enroll(normal, 104), CourseRuleException);

    delete outsider;   // Department'a eklenmedigi icin sahiplik bizde
}

// ------------------------------------------------------------------
// Kural 3: agirliklar ve policy
// ------------------------------------------------------------------
static void testRule3() {
    section("Kural 3: agirlik toplami ve policy");
    Student a(1, "a", "x", "A");
    Course course(201, "Algoritmalar", 3, 5);
    course.enroll(&a);

    CHECK_REJECTED_UNCHANGED(course, course.addAssessment(nullptr), ValidationException);
    CHECK_NOTHROW(course.addAssessment(new Exam("Vize", 40)));
    CHECK(course.getEnrollments()[0].getScoreCount() == 1);   // not vektoru hizalandi

    // Agirlik < 100 iken startGrading reddi
    course.setPolicy(new LetterGradePolicy());
    CHECK_REJECTED_UNCHANGED(course, course.startGrading(), CourseRuleException);

    // Toplam > 100 reddi (40 + 70 = 110)
    Assessment* tooBig = new Exam("Final", 70);
    CHECK_REJECTED_UNCHANGED(course, course.addAssessment(tooBig), CourseRuleException);
    delete tooBig;   // reddedildi: sahiplik bizde
    CHECK(near(course.getTotalWeight(), 40.0));

    CHECK_NOTHROW(course.addAssessment(new Homework("Odev", 20, 10)));
    CHECK_NOTHROW(course.addAssessment(new Project("Proje", 40, 10)));
    CHECK(near(course.getTotalWeight(), 100.0));
    CHECK(course.getEnrollments()[0].getScoreCount() == 3);

    // Toplam tam 100 iken bir tane daha eklenemez
    Assessment* extra = new Homework("Ek", 1, 10);
    CHECK_REJECTED_UNCHANGED(course, course.addAssessment(extra), CourseRuleException);
    delete extra;

    // Agirlik 100 ama policy yok -> red
    Course noPolicy(202, "Politikasiz", 3, 5);
    noPolicy.addAssessment(new Exam("Final", 100));
    CHECK_REJECTED_UNCHANGED(noPolicy, noPolicy.startGrading(), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(noPolicy, noPolicy.setPolicy(nullptr), ValidationException);

    // Kosullar saglaninca gecis basarili
    CHECK_NOTHROW(course.startGrading());
    CHECK(course.getStatus() == CourseStatus::Grading);
}

// ------------------------------------------------------------------
// Kural 4: durum makinesi + not girisi + finalize
// ------------------------------------------------------------------
static void testRule4() {
    section("Kural 4: Open -> Grading -> Finalized");
    Student a(1, "a", "x", "Ali Yilmaz"), b(2, "b", "x", "Berk Kaya"), late(3, "c", "x", "Gec");
    Instructor ins(10, "hoca", "x", "Ayse Demir", "Prof. Dr.");
    Course course(301, "Nesne Yonelimli Programlama", 4, 10, &ins);
    course.addAssessment(new Homework("Odev", 20, 10));
    course.addAssessment(new Exam("Vize", 30));
    course.addAssessment(new Exam("Final", 50, 40));   // final baraji 40
    course.setPolicy(new LetterGradePolicy());
    course.enroll(&a);
    course.enroll(&b);

    // Open iken yasak islemler
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(1, 0, 5), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.finalizeGrades(), CourseRuleException);

    course.startGrading();
    CHECK(course.getStatus() == CourseStatus::Grading);

    // Grading iken yasak islemler
    Assessment* lateAssessment = new Exam("Quiz", 10);
    CHECK_REJECTED_UNCHANGED(course, course.addAssessment(lateAssessment), CourseRuleException);
    delete lateAssessment;
    GradingPolicy* latePolicy = new PassFailPolicy();
    CHECK_REJECTED_UNCHANGED(course, course.setPolicy(latePolicy), CourseRuleException);
    delete latePolicy;
    CHECK_REJECTED_UNCHANGED(course, course.enroll(&late), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.drop(1), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.setInstructor(nullptr), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.startGrading(), CourseRuleException);   // geri/tekrar gecis yok

    // Not girisi: gecersiz durumlar reddedilir, veri degismez
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(99, 0, 5), NotFoundException);
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(1, 3, 50), ValidationException);   // indeks
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(1, -1, 50), ValidationException);
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(1, 0, 11), ValidationException);   // odev max 10
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(1, 1, -1), ValidationException);
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(1, 1, 100.5), ValidationException);

    // Gecerli notlar
    // Ali : odev 8/10 -> 16, vize 75 -> 22.5, final 90 -> 45  => 83.50 (BB)
    // Berk: odev 10/10 -> 20, vize 100 -> 30, final 35 (<40 baraj) => 67.50 ama FF
    CHECK_NOTHROW(course.enterScore(1, 0, 8));
    CHECK_NOTHROW(course.enterScore(1, 1, 75));
    CHECK_NOTHROW(course.enterScore(1, 2, 90));
    CHECK_NOTHROW(course.enterScore(2, 0, 10));
    CHECK_NOTHROW(course.enterScore(2, 1, 100));
    CHECK_NOTHROW(course.enterScore(2, 2, 35));
    CHECK_NOTHROW(course.enterScore(2, 2, 35));   // ayni notu tekrar girmek serbest

    CHECK_NOTHROW(course.finalizeGrades());
    CHECK(course.getStatus() == CourseStatus::Finalized);
    const Enrollment* ea = course.findEnrollment(1);
    const Enrollment* eb = course.findEnrollment(2);
    CHECK(ea != nullptr && eb != nullptr);
    CHECK(near(ea->getAverage(), 83.5));
    CHECK(ea->getLetterGrade() == "BB");
    CHECK(near(eb->getAverage(), 67.5));
    CHECK(eb->getLetterGrade() == "FF");   // final baraji gecilmedi

    // Finalized iken her sey yasak
    CHECK_REJECTED_UNCHANGED(course, course.enterScore(1, 0, 10), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.finalizeGrades(), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.startGrading(), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.enroll(&late), CourseRuleException);
    CHECK_REJECTED_UNCHANGED(course, course.drop(2), CourseRuleException);

    // printGradeList: iki ondalik basamak ve tablo bicimi
    std::ostringstream list;
    course.printGradeList(list);
    std::cout << list.str();
    CHECK(contains(list.str(), "Odev"));
    CHECK(contains(list.str(), "Ortalama"));
    CHECK(contains(list.str(), "8.00"));
    CHECK(contains(list.str(), "83.50"));
    CHECK(contains(list.str(), "67.50"));
    CHECK(contains(list.str(), "FF"));
    // Akis bicim ayarlari geri yuklenmis olmali
    std::ostringstream probe;
    course.printGradeList(probe);
    probe.str("");
    probe << 1.5;
    CHECK(probe.str() == "1.5");
}

// ------------------------------------------------------------------
// Atomik finalize ve gecme/kalma politikasi
// ------------------------------------------------------------------
static void testFinalizeAtomicity() {
    section("Atomik finalizeGrades ve YT/YZ");
    Student a(1, "a", "x", "A"), b(2, "b", "x", "B");
    Course course(401, "Atomik", 3, 5);
    course.addAssessment(new Exam("Final", 100));
    course.setPolicy(new FailingPolicy());
    course.enroll(&a);
    course.enroll(&b);
    course.startGrading();
    course.enterScore(1, 0, 90);   // ilk ogrenci basarili hesaplanir
    course.enterScore(2, 0, 10);   // ikinci ogrencide politika hata firlatir

    CHECK_REJECTED_UNCHANGED(course, course.finalizeGrades(), CourseRuleException);
    CHECK(course.getStatus() == CourseStatus::Grading);
    CHECK(course.findEnrollment(1)->getLetterGrade() == "-");   // ilk ogrenci de degismedi
    CHECK(near(course.findEnrollment(1)->getAverage(), 0.0));

    // Gecme/kalma politikasi
    Course pf(402, "Staj", 2, 5);
    pf.addAssessment(new Project("Rapor", 100, 20));
    pf.setPolicy(new PassFailPolicy(60));
    pf.enroll(&a);
    pf.enroll(&b);
    pf.startGrading();
    pf.enterScore(1, 0, 120);   // bonus: 120 -> 100'e kirpilir
    pf.enterScore(2, 0, 59.995);
    pf.finalizeGrades();
    CHECK(near(pf.findEnrollment(1)->getAverage(), 100.0));
    CHECK(pf.findEnrollment(1)->getLetterGrade() == "YT");
    CHECK(near(pf.findEnrollment(2)->getAverage(), 60.0));   // 59.995 -> 60.00 yuvarlanir
    CHECK(pf.findEnrollment(2)->getLetterGrade() == "YT");
}

// ------------------------------------------------------------------
// Department: login, findCourse, listeleme
// ------------------------------------------------------------------
static void testDepartment() {
    section("Department (WP-10)");
    Department dept("Bilgisayar Muhendisligi");
    auto* ins = new Instructor(10, "hoca", "h1", "Ayse Demir", "Prof. Dr.");
    auto* stu = new Student(1, "ali", "a1", "Ali Yilmaz", 30);
    dept.addUser(ins);
    dept.addUser(stu);

    // Ayni ID / kullanici adi ile ekleme reddi
    Student dupID(1, "baska", "x", "Kopya");
    CHECK_THROWS(dept.addUser(&dupID), ValidationException);
    Student dupName(5, "ali", "x", "Kopya");
    CHECK_THROWS(dept.addUser(&dupName), ValidationException);
    CHECK_THROWS(dept.addUser(nullptr), ValidationException);
    CHECK(dept.getUsers().size() == 2);

    // login
    CHECK(dept.login("ali", "a1") == stu);
    CHECK(dept.login("hoca", "h1") == ins);
    CHECK(dept.login("hoca", "h1")->getRole() == "Instructor");
    CHECK_THROWS(dept.login("ali", "yanlis"), AuthException);
    CHECK_THROWS(dept.login("yok", "a1"), AuthException);
    CHECK_THROWS(dept.login("", ""), AuthException);

    // findCourse
    dept.addCourse(new Course(101, "OOP", 4, 10, ins));
    dept.addCourse(new Course(102, "Mantik", 3, 10));
    CHECK(dept.findCourse(101)->getName() == "OOP");
    CHECK_THROWS(dept.findCourse(999), NotFoundException);
    Course dupCourse(101, "Kopya", 1, 1);
    CHECK_THROWS(dept.addCourse(&dupCourse), ValidationException);
    CHECK(dept.getCourses().size() == 2);

    // Listeleme
    dept.enroll(stu, 101);
    std::ostringstream all, mine, studentView;
    dept.listCourses(all);
    dept.listInstructorCourses(ins, mine);
    dept.listStudentCourses(stu, studentView);
    CHECK(contains(all.str(), "OOP") && contains(all.str(), "Mantik"));
    CHECK(contains(mine.str(), "OOP") && !contains(mine.str(), "Mantik"));
    CHECK(contains(studentView.str(), "OOP"));
    CHECK(contains(studentView.str(), "Toplam kredi: 4 / 30"));
    // Department yikicisi tum User* ve Course* nesnelerini siler.
}

// ------------------------------------------------------------------
int main() {
    std::cout << "===== test_core: Enrollment / Course / Department =====\n";
    testEnrollment();
    testRule1();
    testRule2();
    testRule3();
    testRule4();
    testFinalizeAtomicity();
    testDepartment();

    std::cout << "\n===== SONUC: " << g_passed << " basarili, "
              << g_failed << " basarisiz =====\n";
    return g_failed == 0 ? 0 : 1;
}
