/**
 * @file    Department.h
 * @author  Nazli Humbatova
 * @date    20.12.2026
 * @brief   WP-10: Kullanicilari ve dersleri yoneten Department sinifi.
 *
 * Sorumluluklar:
 *  - Giris (login) islemi
 *  - Ders arama, kayit ve Kural 2 (ogrenciye ozel kredi siniri) denetimi
 *  - Listeleme yardimcilari
 *
 * Sahiplik (UML: Department *-- User, Department *-- Course):
 *  addUser / addCourse ile eklenen nesneleri Department sahiplenir ve
 *  yikicida siler. Ekleme exception ile reddedilirse sahiplik cagirana kalir.
 *  Kopyalama, cift delete'i onlemek icin yasaklanmistir.
 */
#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <iostream>
#include <string>
#include <vector>

class User;
class Student;
class Instructor;
class Course;

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    explicit Department(const std::string& name);
    ~Department();

    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    const std::string& getName() const;
    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;

    // ---- Ekleme (sahiplik Department'a gecer)
    void addUser(User* user);       ///< nullptr / tekrar eden ID veya kullanici adi -> ValidationException
    void addCourse(Course* course); ///< nullptr / tekrar eden ID -> ValidationException

    // ---- UML metotlari
    /// Eslesen kullaniciyi dondurur; yoksa AuthException.
    User* login(const std::string& user, const std::string& pass) const;

    /// ID'si verilen dersi dondurur; yoksa NotFoundException.
    Course* findCourse(int courseID) const;

    /**
     * Kural 2: totalCredits(studentID) + course->getCredits() <= s->getMaxCredits()
     * kontrolunden sonra ogrenciyi derse kaydeder. Herhangi bir kontrol
     * basarisiz olursa exception firlatilir ve hicbir veri degismez.
     */
    void enroll(Student* s, int courseID);

    /// Ogrencinin kayitli oldugu tum derslerin kredi toplami.
    int totalCredits(int studentID) const;

    // ---- Yardimcilar
    User* findUser(int userID) const;   ///< yoksa nullptr
    void listCourses(std::ostream& os = std::cout) const;
    void listInstructorCourses(const Instructor* instructor, std::ostream& os = std::cout) const;
    void listStudentCourses(const Student* student, std::ostream& os = std::cout) const;
};

#endif // DEPARTMENT_H
