/*
 * 25/12/2026
 * Written by Omurhan Isler.
 * Description: Application entry point and ESOGU Computer Engineering sample
 *              data setup (WP-12). Seeds courses (ECTS credits), instructors,
 *              students, assessments, and initial enrollments/grades, then
 *              launches the object-oriented MainMenu.
 *
 * Test Hesaplari (Tum sifreler: 1234):
 *   Ogretim Elemanlari:
 *     - sakyol    (Dr. Ogr. Uyesi Serel Akyol)    : 13025 Nesne Tabanli Programlama I (Finalized, 6 AKTS)
 *     - eyolacan  (Doc. Dr. Esra Nergis Yolacan)  : 13021 Veri Yapilari (Open, %100, 3 AKTS)
 *     - egunal    (Doc. Dr. Efnan Sora Gunal)     : 13020 Sayisal Tasarim (Open, %70, 6 AKTS)
 *     - sisik     (Doc. Dr. Sahin Isik)           : 13023 Numerical Methods (Grading, %100, 4 AKTS)
 *     - uselengil (Dr. Ogr. Uyesi Ugur Selengil)  : 13026 Is Sagligi ve Guvenligi I (Finalized, YT/YZ, 2 AKTS)
 *   Ogrenciler:
 *     - akaya   (1001 Ali Kaya)      : 13/20 AKTS (13025, 13021, 13023)
 *     - zarslan (1002 Zeynep Arslan) : 11/20 AKTS (13025, 13021, 13026)
 *     - edemir  (1003 Emre Demir)    : 10/30 AKTS (13025, 13023) -> 13021'e kaydolursa kontenjan dolar
 *     - scelik  (1004 Selin Celik)   : 12/30 AKTS (13020, 13023, 13026)
 *     - maydin  (1005 Mert Aydin)    :  8/10 AKTS (13020, 13026) -> 13021'e kayit AKTS sinirini asar
 */

#include <exception>
#include <iostream>

#include "Course.h"
#include "Department.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "MainMenu.h"
#include "PassFailGrading.h"
#include "Project.h"
#include "Student.h"

// Sisteme ornek kullanicilari, ESOGU Bilgisayar Muhendisligi derslerini
// (AKTS kredileriyle), degerlendirmeleri ve baslangic kayit/not senaryolarini
// yukler. Tum pointer sahipligi Department ve Course tarafindan devralinir.
static void seedSampleData(Department& dept) {
    // ------------------------------------------------------------------------
    // 1. Ogretim Elemanlari (5 ogretim elemani)
    // ------------------------------------------------------------------------
    Instructor* ins1 = new Instructor(
        2001, "Serel Akyol", "sakyol", "1234", "Dr. Öğr. Üyesi"
    );
    Instructor* ins2 = new Instructor(
        2002, "Esra Nergis Yolaçan", "eyolacan", "1234", "Doç. Dr."
    );
    Instructor* ins3 = new Instructor(
        2003, "Efnan Şora Günal", "egunal", "1234", "Doç. Dr."
    );
    Instructor* ins4 = new Instructor(
        2004, "Şahin Işık", "sisik", "1234", "Doç. Dr."
    );
    Instructor* ins5 = new Instructor(
        2005, "Uğur Selengil", "uselengil", "1234", "Dr. Öğr. Üyesi"
    );

    dept.addUser(ins1);
    dept.addUser(ins2);
    dept.addUser(ins3);
    dept.addUser(ins4);
    dept.addUser(ins5);

    // ------------------------------------------------------------------------
    // 2. Ogrenciler (5 temsili ogrenci, AKTS limitleri ile)
    // ------------------------------------------------------------------------
    Student* stu1 = new Student(1001, "Ali Kaya", "akaya", "1234", 20);
    Student* stu2 = new Student(1002, "Zeynep Arslan", "zarslan", "1234", 20);
    Student* stu3 = new Student(1003, "Emre Demir", "edemir", "1234", 30);
    Student* stu4 = new Student(1004, "Selin Çelik", "scelik", "1234", 30);
    // Kural 2 (maksimum kredi siniri) testini kolaylastirmak icin dusuk limit
    Student* stu5 = new Student(1005, "Mert Aydın", "maydin", "1234", 10);

    dept.addUser(stu1);
    dept.addUser(stu2);
    dept.addUser(stu3);
    dept.addUser(stu4);
    dept.addUser(stu5);

    // ------------------------------------------------------------------------
    // 3. Dersler ve Degerlendirmeler (5 ders, her derste 3 degerlendirme)
    //    Ders ID'leri ESOGU ders kodlarinin son 5 hanesi, krediler AKTS'dir.
    // ------------------------------------------------------------------------

    // 13025: Harf notlu, barajli final iceren, kesinlestirilecek ders (6 AKTS)
    // (Yonergedeki not hesabi ve barajdan FF kalma ornegini birebir gosterir)
    Course* oop = new Course(
        13025, "Nesne Tabanlı Programlama I", 6, 3, ins1, new LetterGrading()
    );
    oop->addAssessment(new Exam("Vize", 30.0, 0.0));
    oop->addAssessment(new Homework("Ödev", 20.0, 10.0));
    oop->addAssessment(new Exam("Final", 50.0, 40.0));
    dept.addCourse(oop);

    // 13021: Open durumunda, agirligi tam %100 ve kapasitesi 3 olan ders (3 AKTS)
    // (Kural 1 kontenjan/mukerrer kayit ve Kural 2 kredi siniri testleri icin)
    Course* ds = new Course(
        13021, "Veri Yapıları", 3, 3, ins2, new LetterGrading()
    );
    ds->addAssessment(new Exam("Vize", 35.0, 0.0));
    ds->addAssessment(new Homework("Ödev", 25.0, 100.0));
    ds->addAssessment(new Exam("Final", 40.0, 45.0));
    dept.addCourse(ds);

    // 13020: Open durumunda, 3 degerlendirmesi olan ancak toplam agirligi
    // %70'te birakilmis ders (6 AKTS - Kural 3 agirlik dogrulamasi icin)
    Course* digital = new Course(
        13020, "Sayısal Tasarım", 6, 30, ins3, new LetterGrading()
    );
    digital->addAssessment(new Homework("Ödev 1", 20.0, 100.0));
    digital->addAssessment(new Homework("Ödev 2", 20.0, 100.0));
    digital->addAssessment(new Project("Proje", 30.0, 10.0));
    dept.addCourse(digital);

    // 13023: Grading durumunda, bonuslu proje iceren ders (4 AKTS)
    // (Not girisi, aralik disi puan testi ve kesinlestirme akisi icin)
    Course* numMethods = new Course(
        13023, "Numerical Methods", 4, 30, ins4, new LetterGrading()
    );
    numMethods->addAssessment(new Exam("Midterm", 30.0, 0.0));
    numMethods->addAssessment(new Project("Project", 40.0, 15.0));
    numMethods->addAssessment(new Exam("Final", 30.0, 40.0));
    dept.addCourse(numMethods);

    // 13026: PassFailGrading (YT/YZ) politikali, kesinlestirilecek ders (2 AKTS)
    Course* ohs = new Course(
        13026, "İş Sağlığı ve Güvenliği I", 2, 30, ins5, new PassFailGrading()
    );
    ohs->addAssessment(new Homework("Ödev", 20.0, 100.0));
    ohs->addAssessment(new Project("Proje", 30.0, 10.0));
    ohs->addAssessment(new Exam("Final", 50.0, 50.0));
    dept.addCourse(ohs);

    // ------------------------------------------------------------------------
    // 4. Baslangic Ogrenci Kayitlari (Department::enroll AKTS sinirini denetler)
    // ------------------------------------------------------------------------
    // 13025 - Nesne Tabanli Programlama I (3/3)
    dept.enroll(stu1, 13025);
    dept.enroll(stu2, 13025);
    dept.enroll(stu3, 13025);

    // 13021 - Veri Yapilari (2/3 - 1 kisilik kontenjan acik)
    dept.enroll(stu1, 13021);
    dept.enroll(stu2, 13021);

    // 13020 - Sayisal Tasarim (2/30)
    dept.enroll(stu4, 13020);
    dept.enroll(stu5, 13020);

    // 13023 - Numerical Methods (3/30)
    dept.enroll(stu1, 13023);
    dept.enroll(stu3, 13023);
    dept.enroll(stu4, 13023);

    // 13026 - Is Sagligi ve Guvenligi I (3/30)
    dept.enroll(stu2, 13026);
    dept.enroll(stu4, 13026);
    dept.enroll(stu5, 13026);

    // ------------------------------------------------------------------------
    // 5. Durum Gecisleri ve Ornek Not Girisleri
    // ------------------------------------------------------------------------

    // 13025: Open -> Grading -> Finalized (Harf notu ve final baraji ornegi)
    oop->startGrading();
    // Ali Kaya: 70*0.30 + (8/10)*20 + 60*0.50 = 67.00 -> DC
    oop->enterScore(1001, 0, 70.0);
    oop->enterScore(1001, 1, 8.0);
    oop->enterScore(1001, 2, 60.0);
    // Zeynep Arslan: 63.00 ancak Final 35 < 40 baraji -> FF
    oop->enterScore(1002, 0, 85.0);
    oop->enterScore(1002, 1, 10.0);
    oop->enterScore(1002, 2, 35.0);
    // Emre Demir: 91.60 -> AA
    oop->enterScore(1003, 0, 92.0);
    oop->enterScore(1003, 1, 9.5);
    oop->enterScore(1003, 2, 90.0);
    oop->finalizeGrades();

    // 13023: Open -> Grading (Bonuslu proje notu dahil kismi not girisi)
    numMethods->startGrading();
    numMethods->enterScore(1001, 0, 80.0);
    numMethods->enterScore(1001, 1, 110.0); // 100 + 15 bonus siniri icinde
    numMethods->enterScore(1001, 2, 85.0);
    numMethods->enterScore(1003, 0, 75.0);
    numMethods->enterScore(1003, 1, 95.0);  // Final notu menuden girilmek uzere acik
    numMethods->enterScore(1004, 0, 60.0);
    numMethods->enterScore(1004, 1, 70.0);
    numMethods->enterScore(1004, 2, 55.0);

    // 13026: Open -> Grading -> Finalized (PassFailGrading: YT ve YZ ornekleri)
    ohs->startGrading();
    // Zeynep Arslan: 82.00 ve baraj gecti -> YT
    ohs->enterScore(1002, 0, 85.0);
    ohs->enterScore(1002, 1, 90.0);
    ohs->enterScore(1002, 2, 76.0);
    // Selin Celik: 72.00 ancak Final 45 < 50 baraji -> YZ
    ohs->enterScore(1004, 0, 90.0);
    ohs->enterScore(1004, 1, 105.0);
    ohs->enterScore(1004, 2, 45.0);
    // Mert Aydin: 52.50 < 60 -> YZ
    ohs->enterScore(1005, 0, 50.0);
    ohs->enterScore(1005, 1, 55.0);
    ohs->enterScore(1005, 2, 52.0);
    ohs->finalizeGrades();
}

int main() {
    try {
        Department dept("ESOGÜ Bilgisayar Mühendisliği");
        seedSampleData(dept);

        MainMenu mainMenu(dept);
        mainMenu.run();
    } catch (const std::exception& e) {
        std::cerr << "\033[1;31m[FATAL] " << e.what() << "\033[0m" << std::endl;
        return 1;
    }

    return 0;
}
