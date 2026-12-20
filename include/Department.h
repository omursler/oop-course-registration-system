/*
 * Author: Nazli Humbatova
 * Date: 20.12.2026
 * Description: Department class (WP-10). Kullanicilari ve dersleri tutar,
 *              giris, ders arama ve kredi sinirli kayit islemlerini yurutur.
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
    std::vector<User*> users;      // Department sahiptir (composition)
    std::vector<Course*> courses;  // Department sahiptir (composition)

public:
    explicit Department(const std::string& name);
    ~Department();

    // Sahip olunan pointer'lar nedeniyle kopyalama kapatilmistir.
    Department(const Department&) = delete;
    Department& operator=(const Department&) = delete;

    std::string getName() const;
    const std::vector<User*>& getUsers() const;
    const std::vector<Course*>& getCourses() const;

    // Sahipligi ALIR. Ayni ID varsa nesneyi siler ve exception firlatir.
    void addUser(User* u);
    void addCourse(Course* c);

    // Hesap bulunamazsa exception firlatir.
    User* login(const std::string& user, const std::string& pass) const;

    // Ders bulunamazsa exception firlatir.
    Course* findCourse(int courseID) const;

    // Kural 2: kredi sinirini denetler, sonra Course::enroll() cagirir.
    void enroll(Student* s, int courseID);
    void drop(int studentID, int courseID);

    int totalCredits(int studentID) const;
    std::vector<Course*> coursesOfStudent(int studentID) const;
    std::vector<Course*> coursesOfInstructor(const Instructor* instructor) const;

    void printCourses(std::ostream& os = std::cout) const;
};

#endif
