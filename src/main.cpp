/*
 * 21/12/2026
 * Demo main.cpp (test/menu-demo branch)
 *
 * Test Hesaplari:
 *   Ogretim Elemani 1 : ayilmaz / 1234  (101 OOP I, 102 Veri Yapilari)
 *   Ogretim Elemani 2 : mdemir  / 1234  (103 Yazilim Muhendisligi)
 *   Ogrenci 1         : akaya   / 1234  (Max 12 kredi, 101'e kayitli)
 *   Ogrenci 2         : zarslan / 1234  (Max 20 kredi)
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

int main() {
    try {
        Department dept("Bilgisayar Mühendisliği");

        Instructor* ins1 = new Instructor(2001, "Ayşe Yılmaz", "ayilmaz", "1234", "Dr. Öğr. Üyesi");
        Instructor* ins2 = new Instructor(2002, "Mehmet Demir", "mdemir", "1234", "Prof. Dr.");
        dept.addUser(ins1);
        dept.addUser(ins2);

        Student* stu1 = new Student(1001, "Ali Kaya", "akaya", "1234", 12);
        Student* stu2 = new Student(1002, "Zeynep Arslan", "zarslan", "1234", 20);
        dept.addUser(stu1);
        dept.addUser(stu2);

        Course* oop = new Course(101, "Nesne Tabanlı Programlama I", 4, 2, ins1, new LetterGrading());
        oop->addAssessment(new Exam("Vize", 40.0, 0.0));
        oop->addAssessment(new Exam("Final", 60.0, 40.0));
        dept.addCourse(oop);

        Course* ds = new Course(102, "Veri Yapıları", 5, 30, ins1, new LetterGrading());
        ds->addAssessment(new Homework("Ödev 1", 30.0, 100.0));
        dept.addCourse(ds);

        Course* se = new Course(103, "Yazılım Mühendisliği", 4, 30, ins2, new PassFailGrading());
        se->addAssessment(new Project("Dönem Projesi", 100.0, 10.0));
        dept.addCourse(se);

        dept.enroll(stu1, 101);

        MainMenu mainMenu(dept);
        mainMenu.run();
    } catch (const std::exception& e) {
        std::cerr << "\033[1;31m[FATAL] " << e.what() << "\033[0m" << std::endl;
        return 1;
    }

    return 0;
}
