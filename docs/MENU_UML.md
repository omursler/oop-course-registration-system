# Menü Sınıf Hiyerarşisi — Tasarım ve UML Diyagramı

Bu doküman, Ders Kayıt ve Not Sistemi projesinde menülerin nesne (object) olarak modellenmesi için belirlenen sınıf tasarımını ve UML diyagramını içerir.

## Tasarım Kararları

- **Mimari ve Tasarım Deseni:** Soyut taban sınıf (`Menu`) ve üç somut alt sınıf (`MainMenu`, `StudentMenu`, `InstructorMenu`) ile **Template Method** tasarım deseni kullanılır.
- **Veri–Görünüm Ayrımı (`getTitle` / `getOptions`):** Alt sınıflar seçenekleri kendileri ekrana basmaz; `getTitle()` ve `getOptions()` pure virtual metotlarıyla veriyi döndürür. Seçili satırı vurgulama (`selectedIndex`), çizim ve tuş okuma mantığı tek merkezde (`Menu`) toplanır.
- **Seçim İşleme:** Seçilen öğenin 0-tabanlı vektör indeksi (`0 .. N-1`) `handleChoice(int choice)` metoduna iletilir ve alt sınıflarda klasik `switch-case` ile işlenir.
- **Platform Bağımsız Terminal Soyutlaması (`Terminal` + RAII):**
  - İşletim sistemine özel tuş okuma (`#ifdef _WIN32` → `<conio.h>`, Linux/POSIX → `<termios.h>`) ve ekran temizleme kodları ayrı bir `Terminal` sınıfında izole edilir (*Single Responsibility Principle*).
  - Linux tarafında `termios` *raw mode* yalnızca tuş okuma (`readKey`) süresince bir **RAII** koruyucu ile açılır ve kapsam bitiminde (exception olsa dahi) eski terminal ayarlarına geri döndürülür. Böylece `cin` / `readInput<T>` çağrıları normal (cooked) modda sorunsuz çalışır.
- **Etkileşim ve Gezinti Akışı:**
  - **Yukarı / Aşağı Ok:** Seçenekler arasında gezer; ilk ve son öğede durur (wrap-around yok).
  - **Enter:** Onay sormadan ilgili işlemi doğrudan çalıştırır.
  - **Sol Ok (`←`):** Bir önceki menüye dönmek için `onBack()` kanca (*hook*) metodunu tetikler. Varsayılan davranış `stop()` çağırarak oturumu kapatmaktır; `MainMenu` en üst menü olduğu için `onBack()` metodunu boş geçerek kazara çıkış yapılmasını engelleyebilir.
  - **İşlem Sonrası Dönüş (`shouldWait` / `skipWait`):** `handleChoice` tamamlandıktan sonra menü hâlâ çalışıyorsa (`running && shouldWait`), çıktının veya hata mesajının okunabilmesi için `Terminal::waitForKey()` ile tek tuşa basılması beklenir. Alt menü açıp dönen işlemler (`MainMenu` → `StudentMenu` / `InstructorMenu`) ekstra bekleme olmaması için `skipWait()` çağırır; exception durumunda hata mesajı silinmesin diye `shouldWait` tekrar `true` yapılır.
- **Döngü ve Hata Yönetimi:** `Menu` içinde `bool running` ve `bool shouldWait` bayrakları, `protected stop()` / `skipWait()` metotları ve `Menu::run()` içinde merkezi `try-catch (const std::exception& e)` bloğu bulunur.
- **Girdi Okuma:** Form/veri girişleri için `Menu.h` içinde tanımlı `template <typename T> T readInput(const string& prompt) const` ve boşluklu metinler için isteğe bağlı `readLine(const string& prompt) const` kullanılır.

> **Not:** PDF'teki UML diyagramı kuralına uygun olarak constructor'lar, destructor'lar (`Menu` için `virtual ~Menu()`) ve rutin getter/setter metotları diyagramlarda gösterilmemiştir. `Department`, `Student` ve `Instructor` bağlantıları taslak referans ilişkisi olarak verilmiştir.

---

## UML Diyagramı (Mermaid)

```mermaid
classDiagram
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

    class Department
    class Student
    class Instructor

    Menu <|-- MainMenu
    Menu <|-- StudentMenu
    Menu <|-- InstructorMenu

    Menu ..> Terminal : uses
    Terminal ..> Key : returns

    MainMenu --> Department
    StudentMenu --> Student
    StudentMenu --> Department
    InstructorMenu --> Instructor
    InstructorMenu --> Department

    Student ..> StudentMenu : creates in showMenu
    Instructor ..> InstructorMenu : creates in showMenu
```

---

## UML Diyagramı (Metin / ASCII)

```text
   +--------------------+            +-------------------------------+
   |  <<enumeration>>   |            |           Terminal            |
   |        Key         | <......... |-------------------------------|
   +--------------------+  (returns) | + readKey(): Key        [st]  |
   | Up                 |            | + clearScreen(): void   [st]  |
   | Down               |            | + waitForKey(): void    [st]  |
   | Left               |            +-------------------------------+
   | Enter              |                            ^
   | Other              |                            : (uses)
   +--------------------+                            :
                       +---------------------------------------------------------+
                       |                     Menu {abstract}                     |
                       +---------------------------------------------------------+
                       | - running: bool                                         |
                       | - shouldWait: bool                                      |
                       +---------------------------------------------------------+
                       | - render(title, options, selectedIndex): void           |
                       | - selectOption(title, options): int                     |
                       | # stop(): void                                          |
                       | # skipWait(): void                                      |
                       | # onBack(): void                                        |
                       | # readInput<T>(prompt: string): T                       |
                       | # readLine(prompt: string): string                      |
                       | # getTitle(): string = 0                                |
                       | # getOptions(): vector<string> = 0                      |
                       | # handleChoice(choice: int): void = 0                   |
                       | + run(): void                                           |
                       +---------------------------------------------------------+
                                                    ^
                                                    | (inheritance)
                +-----------------------------------+-----------------------------------+
                |                                   |                                   |
+-------------------------------+   +-------------------------------+   +-------------------------------+
|           MainMenu            |   |          StudentMenu          |   |        InstructorMenu         |
+-------------------------------+   +-------------------------------+   +-------------------------------+
| - dept: Department&           |   | - student: Student&           |   | - instructor: Instructor&     |
|                               |   | - dept: Department&           |   | - dept: Department&           |
+-------------------------------+   +-------------------------------+   +-------------------------------+
| # getTitle(): string          |   | # getTitle(): string          |   | # getTitle(): string          |
| # getOptions(): vector<str>   |   | # getOptions(): vector<str>   |   | # getOptions(): vector<str>   |
| # handleChoice(int): void     |   | # handleChoice(int): void     |   | # handleChoice(int): void     |
| # onBack(): void              |   |                               |   |                               |
+-------------------------------+   +-------------------------------+   +-------------------------------+
                |                                 |               ^                   |               ^
                |                                 |               : (creates)         |               : (creates)
                |                                 v               :                   v               :
                +-----> [Department] <------------+--- [Student] -+             [Instructor] ---------+
```

---

## Sembol ve İlişki Açıklamaları

| Sembol | Anlamı |
| :--- | :--- |
| `-` | `private` |
| `#` | `protected` |
| `+` | `public` |
| `[st]` / `$` | `static` metot |
| `= 0` / `*` | Pure virtual (soyut) metot — alt sınıflarda override edilmelidir |
| `<\|--` / `^` | Kalıtım (*Inheritance*) |
| `-->` | İlişki (*Association*) — menünün işlem yaparken tuttuğu referans |
| `..>` | Bağımlılık (*Dependency*) — geçici kullanım veya oluşturma ilişkisi |
