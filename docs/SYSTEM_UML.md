# Ders Kayıt ve Not Sistemi — Ana Sistem UML Diyagramı

Bu doküman, proje şartnamesindeki (`26-27 OOP_I Proje-1`) domain sınıfları ile nesne tabanlı `Menu` hiyerarşisi ve platform bağımsız `Terminal` modülünün birleştirilmiş ana sınıf diyagramını içerir.

> **Not:** PDF'teki UML kuralına uygun olarak constructor'lar, destructor'lar (RAII yapısı nedeniyle `RawModeGuard` hariç) ve rutin getter/setter metotları diyagramda gizlenmiştir. Soyut taban sınıfların (`User`, `Assessment`, `GradingPolicy`, `Menu`) destructor'ları kodda `virtual` olarak tanımlanmalıdır.

```mermaid
classDiagram
    %% ==================== KULLANICILAR ====================
    class User {
        <<abstract>>
        -int userID
        -string name
        -string username
        -string password
        +getID() int
        +checkAccount(user: string, pass: string) bool
        +getRole()* string
        +showMenu(dept: Department&)* void
        +printProperties()* void
    }

    class Student {
        -int maxCredits
        +getRole() string
        +showMenu(dept: Department&) void
        +printProperties() void
    }

    class Instructor {
        -string title
        +getRole() string
        +showMenu(dept: Department&) void
        +printProperties() void
    }

    %% ==================== BOLUM, DERS VE KAYIT ====================
    class Department {
        -string name
        -vector~User*~ users
        -vector~Course*~ courses
        +login(user: string, pass: string) User*
        +findCourse(courseID: int) Course*
        +enroll(s: Student*, courseID: int) void
        +totalCredits(studentID: int) int
    }

    class CourseStatus {
        <<enumeration>>
        Open
        Grading
        Finalized
    }

    class Course {
        -int courseID
        -string name
        -int credits
        -int capacity
        -CourseStatus status
        -Instructor* instructor
        -vector~Assessment*~ assessments
        -vector~Enrollment~ enrollments
        -GradingPolicy* policy
        +getID() int
        +addAssessment(a: Assessment*) void
        +setPolicy(p: GradingPolicy*) void
        +enroll(s: Student*) void
        +drop(studentID: int) void
        +startGrading() void
        +enterScore(studentID: int, index: int, score: double) void
        +finalizeGrades() void
        +printGradeList() void
        +printProperties() void
    }

    class Enrollment {
        -Student* student
        -vector~double~ scores
        -double average
        -string letterGrade
        +setScore(index: int, score: double) void
        +calculateAverage(assessments: vector~Assessment*~) double
        +setLetterGrade(g: string) void
    }

    %% ==================== DEGERLENDIRME ====================
    class Assessment {
        <<abstract>>
        -string name
        -double weight
        +getWeight() double
        +getMaxScore()* double
        +validateScore(score: double) void
        +contribution(score: double)* double
        +isPassing(score: double) bool
    }

    class Exam {
        -double minScore
        +getMaxScore() double
        +contribution(score: double) double
        +isPassing(score: double) bool
    }

    class Homework {
        -double maxScore
        +getMaxScore() double
        +contribution(score: double) double
    }

    class Project {
        -double bonusLimit
        +getMaxScore() double
        +contribution(score: double) double
    }

    %% ==================== NOTLANDIRMA POLITIKASI ====================
    class GradingPolicy {
        <<abstract>>
        +letterFor(average: double, passed: bool)* string
    }

    class LetterGrading {
        +letterFor(average: double, passed: bool) string
    }

    class PassFailGrading {
        +letterFor(average: double, passed: bool) string
    }

    %% ==================== MENU VE TERMINAL (UI) ====================
    class Key {
        <<enumeration>>
        Up
        Down
        Left
        Enter
        Other
    }

    class Terminal {
        +readKey()$ Key
        +clearScreen()$ void
        +waitForKey(prompt: string)$ void
    }

    class RawModeGuard {
        <<RAII - Linux/POSIX only>>
        -termios originalSettings
        +RawModeGuard()
        +~RawModeGuard()
    }

    class Menu {
        <<abstract>>
        -bool running
        -bool shouldWait
        -render(title: string, options: vector~string~, selectedIndex: int) void
        -selectOption(title: string, options: vector~string~) int
        #stop() void
        #skipWait() void
        #onBack() void
        #readInput(prompt: string) T
        #readLine(prompt: string) string
        #getTitle()* string
        #getOptions()* vector~string~
        #handleChoice(choice: int)* void
        +run() void
    }

    class MainMenu {
        -Department& dept
        #getTitle() string
        #getOptions() vector~string~
        #handleChoice(choice: int) void
        #onBack() void
    }

    class StudentMenu {
        -Student& student
        -Department& dept
        #getTitle() string
        #getOptions() vector~string~
        #handleChoice(choice: int) void
    }

    class InstructorMenu {
        -Instructor& instructor
        -Department& dept
        #getTitle() string
        #getOptions() vector~string~
        #handleChoice(choice: int) void
    }

    %% ==================== ILISKILER (PDF - DOMAIN) ====================
    User <|-- Student
    User <|-- Instructor

    Department *-- "0..*" User
    Department *-- "0..*" Course

    Instructor "1" -- "0..*" Course : teaches
    Course *-- "0..*" Assessment
    Course *-- "0..*" Enrollment
    Student "1" -- "0..*" Enrollment
    Course "0..*" -- "1" GradingPolicy
    Course --> CourseStatus

    Assessment <|-- Exam
    Assessment <|-- Homework
    Assessment <|-- Project

    GradingPolicy <|-- LetterGrading
    GradingPolicy <|-- PassFailGrading

    %% ==================== ILISKILER (UI & ENTEGRASYON) ====================
    Menu <|-- MainMenu
    Menu <|-- StudentMenu
    Menu <|-- InstructorMenu

    Menu ..> Terminal : uses
    Terminal ..> Key : returns
    Terminal ..> RawModeGuard : creates in readKey

    MainMenu --> Department
    StudentMenu --> Student
    StudentMenu --> Department
    InstructorMenu --> Instructor
    InstructorMenu --> Department

    Student ..> StudentMenu : creates in showMenu
    Instructor ..> InstructorMenu : creates in showMenu
```

## Sembol ve İlişki Özeti

| Sembol | Anlamı |
| :--- | :--- |
| `-` / `#` / `+` | `private` / `protected` / `public` |
| `*` | Pure virtual (`= 0`) metot |
| `$` | `static` metot |
| `<\|--` | Kalıtım (*Inheritance*) |
| `*--` | Bileşim (*Composition*) |
| `--` / `-->` | İlişki (*Association*) |
| `..>` | Bağımlılık (*Dependency*) |
