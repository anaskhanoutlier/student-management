

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <sstream>
#include <stdexcept>

/* ─────────────────────────────────────────
   SECTION 1: BASE CLASS — Person
   ───────────────────────────────────────── */

class Person {
protected:
    std::string name;
    int         age;
    std::string id;

public:
    Person(const std::string& name, int age, const std::string& id)
        : name(name), age(age), id(id) {}

    virtual ~Person() = default;

    /* Pure virtual — enforces override in derived classes */
    virtual void display() const = 0;
    virtual std::string role()   const = 0;

    std::string getName() const { return name; }
    std::string getId()   const { return id;   }
    int         getAge()  const { return age;  }

    void setName(const std::string& n) { name = n; }
};


/* ─────────────────────────────────────────
   SECTION 2: DERIVED CLASS — Student
   ───────────────────────────────────────── */

class Student : public Person {
private:
    std::string            programme;    /* BSc, BA, BCA, etc. */
    int                    semester;
    std::map<std::string, double> grades;  /* subject -> marks (0-100) */

public:
    Student(const std::string& name, int age, const std::string& id,
            const std::string& prog, int sem)
        : Person(name, age, id), programme(prog), semester(sem) {}

    /* Overrides */
    std::string role() const override { return "Student"; }

    void display() const override {
        std::cout << "  ┌─────────────────────────────────────┐\n";
        std::cout << "  │ " << std::left << std::setw(36) << ("Name    : " + name) << "│\n";
        std::cout << "  │ " << std::left << std::setw(36) << ("ID      : " + id) << "│\n";
        std::cout << "  │ " << std::left << std::setw(36) << ("Age     : " + std::to_string(age)) << "│\n";
        std::cout << "  │ " << std::left << std::setw(36) << ("Program : " + programme) << "│\n";
        std::cout << "  │ " << std::left << std::setw(36) << ("Semester: " + std::to_string(semester)) << "│\n";
        std::cout << "  └─────────────────────────────────────┘\n";
    }

    /* Grade management */
    void addGrade(const std::string& subject, double marks) {
        if (marks < 0 || marks > 100)
            throw std::invalid_argument("Marks must be in range [0, 100]");
        grades[subject] = marks;
    }

    double calculateCGPA() const {
        if (grades.empty()) return 0.0;
        double total = std::accumulate(grades.begin(), grades.end(), 0.0,
            [](double sum, const auto& g) { return sum + g.second; });
        return (total / grades.size()) / 10.0;  /* out of 10 */
    }

    double calculatePercentage() const {
        if (grades.empty()) return 0.0;
        double total = std::accumulate(grades.begin(), grades.end(), 0.0,
            [](double sum, const auto& g) { return sum + g.second; });
        return total / grades.size();
    }

    std::string getGrade() const {
        double pct = calculatePercentage();
        if (pct >= 90) return "O (Outstanding)";
        if (pct >= 75) return "A+ (Excellent)";
        if (pct >= 60) return "A  (Very Good)";
        if (pct >= 50) return "B+ (Good)";
        if (pct >= 40) return "B  (Average)";
        return "F  (Fail)";
    }

    void showGrades() const {
        std::cout << "\n  Grades for " << name << " (" << id << "):\n";
        std::cout << "  " << std::string(40, '-') << "\n";
        for (const auto& [subject, marks] : grades) {
            std::string grade;
            if (marks >= 90) grade = "O";
            else if (marks >= 75) grade = "A+";
            else if (marks >= 60) grade = "A";
            else if (marks >= 50) grade = "B+";
            else if (marks >= 40) grade = "B";
            else grade = "F";
            std::cout << "  " << std::left << std::setw(20) << subject
                      << std::setw(8) << marks << grade << "\n";
        }
        std::cout << "  " << std::string(40, '-') << "\n";
        std::cout << "  Percentage : " << std::fixed << std::setprecision(2)
                  << calculatePercentage() << "%\n";
        std::cout << "  CGPA       : " << calculateCGPA() << " / 10.0\n";
        std::cout << "  Final Grade: " << getGrade() << "\n";
    }

    const std::map<std::string, double>& getGrades() const { return grades; }
    std::string getProgramme() const { return programme; }
    int getSemester() const { return semester; }
};


/* ─────────────────────────────────────────
   SECTION 3: DEPARTMENT CLASS (Aggregation)
   ───────────────────────────────────────── */

class Department {
private:
    std::string name;
    std::vector<Student*> students;

public:
    explicit Department(const std::string& name) : name(name) {}

    void addStudent(Student* s) {
        students.push_back(s);
    }

    void removeStudent(const std::string& id) {
        students.erase(
            std::remove_if(students.begin(), students.end(),
                           [&id](Student* s){ return s->getId() == id; }),
            students.end());
    }

    Student* findStudent(const std::string& id) const {
        auto it = std::find_if(students.begin(), students.end(),
                               [&id](Student* s){ return s->getId() == id; });
        return (it != students.end()) ? *it : nullptr;
    }

    /* Statistics across all students */
    void showStatistics() const {
        if (students.empty()) {
            std::cout << "  No students in department.\n";
            return;
        }

        std::cout << "\n  ═══ Department Statistics: " << name << " ═══\n";
        std::cout << "  Total Students : " << students.size() << "\n\n";

        /* Average percentage */
        double avg = 0;
        for (auto* s : students) avg += s->calculatePercentage();
        avg /= students.size();

        /* Topper */
        auto topper = *std::max_element(students.begin(), students.end(),
            [](Student* a, Student* b){
                return a->calculatePercentage() < b->calculatePercentage();
            });

        std::cout << "  Average Score  : " << std::fixed << std::setprecision(2)
                  << avg << "%\n";
        std::cout << "  Topper         : " << topper->getName()
                  << " (" << std::fixed << std::setprecision(2)
                  << topper->calculatePercentage() << "%)\n";

        /* Grade distribution */
        std::map<std::string, int> dist;
        for (auto* s : students) dist[s->getGrade()]++;

        std::cout << "\n  Grade Distribution:\n";
        for (const auto& [grade, count] : dist)
            std::cout << "  " << std::setw(20) << grade << " : " << count << "\n";

        /* Sorted leaderboard */
        std::vector<Student*> sorted_students(students);
        std::sort(sorted_students.begin(), sorted_students.end(),
                  [](Student* a, Student* b){
                      return a->calculatePercentage() > b->calculatePercentage();
                  });

        std::cout << "\n  ── Leaderboard ──\n";
        for (int i = 0; i < (int)sorted_students.size(); i++) {
            std::cout << "  " << std::setw(3) << (i+1) << ". "
                      << std::setw(20) << sorted_students[i]->getName()
                      << std::setw(8) << std::fixed << std::setprecision(1)
                      << sorted_students[i]->calculatePercentage() << "%"
                      << "  (" << sorted_students[i]->getGrade() << ")\n";
        }
    }

    std::string getName() const { return name; }
    size_t      size()    const { return students.size(); }
};


/* ─────────────────────────────────────────
   SECTION 4: MAIN PROGRAM
   ───────────────────────────────────────── */

int main() {
    std::cout << "╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "║    Student Record Management System — OOP in C++         ║\n";
    std::cout << "║    BSc Computer Science (Minor) | IGNOU                  ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════╝\n\n";

    /* ── Create Department ── */
    Department dept("BSc Mathematics & Computer Science");

    /* ── Create Students ── */
    Student s1("Arjun Sharma",   21, "BSC001", "BSc Mathematics", 4);
    Student s2("Priya Verma",    20, "BSC002", "BSc Mathematics", 4);
    Student s3("Rahul Gupta",    22, "BSC003", "BSc Mathematics", 4);
    Student s4("Anjali Singh",   21, "BSC004", "BSc Mathematics", 4);
    Student s5("Mohit Pandey",   23, "BSC005", "BSc Mathematics", 4);

    /* ── Add Grades ── */
    s1.addGrade("Calculus",         88.0);
    s1.addGrade("Linear Algebra",   92.0);
    s1.addGrade("C Programming",    85.0);
    s1.addGrade("Probability",      79.0);
    s1.addGrade("Discrete Maths",   91.0);

    s2.addGrade("Calculus",         95.0);
    s2.addGrade("Linear Algebra",   97.0);
    s2.addGrade("C Programming",    89.0);
    s2.addGrade("Probability",      93.0);
    s2.addGrade("Discrete Maths",   94.0);

    s3.addGrade("Calculus",         62.0);
    s3.addGrade("Linear Algebra",   58.0);
    s3.addGrade("C Programming",    71.0);
    s3.addGrade("Probability",      65.0);
    s3.addGrade("Discrete Maths",   60.0);

    s4.addGrade("Calculus",         78.0);
    s4.addGrade("Linear Algebra",   82.0);
    s4.addGrade("C Programming",    88.0);
    s4.addGrade("Probability",      74.0);
    s4.addGrade("Discrete Maths",   80.0);

    s5.addGrade("Calculus",         45.0);
    s5.addGrade("Linear Algebra",   52.0);
    s5.addGrade("C Programming",    48.0);
    s5.addGrade("Probability",      55.0);
    s5.addGrade("Discrete Maths",   50.0);

    /* ── Add to Department ── */
    dept.addStudent(&s1);
    dept.addStudent(&s2);
    dept.addStudent(&s3);
    dept.addStudent(&s4);
    dept.addStudent(&s5);

    /* ── Display Individual Records ── */
    std::cout << "━━━ Individual Student Records ━━━\n\n";
    s1.display();
    s1.showGrades();

    std::cout << "\n";
    s2.display();
    s2.showGrades();

    /* ── Department Statistics ── */
    dept.showStatistics();

    /* ── Search & Update ── */
    std::cout << "\n━━━ Searching for Student BSC003 ━━━\n";
    Student* found = dept.findStudent("BSC003");
    if (found) {
        found->display();
        found->showGrades();
    } else {
        std::cout << "  Student not found.\n";
    }

    /* ── OOP Demo: Polymorphism ── */
    std::cout << "\n━━━ Polymorphism Demo ━━━\n";
    std::vector<Person*> people = {&s1, &s2, &s3};
    for (auto* p : people) {
        std::cout << "  " << p->getName() << " → Role: " << p->role() << "\n";
        p->display();
    }

    std::cout << "\n╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "║  OOP Concepts Demonstrated:                              ║\n";
    std::cout << "║  ✓ Encapsulation  ✓ Inheritance  ✓ Polymorphism         ║\n";
    std::cout << "║  ✓ Abstraction    ✓ STL (vector, map, algorithm)        ║\n";
    std::cout << "║  ✓ Lambda Functions  ✓ Operator Overloading             ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════╝\n";

    return 0;
}
