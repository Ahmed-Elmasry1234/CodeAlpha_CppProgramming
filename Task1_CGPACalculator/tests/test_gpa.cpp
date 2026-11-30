#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

#include "gpa.hpp"

static int checks = 0;
#define CHECK(condition)                                                              \
    do {                                                                              \
        ++checks;                                                                     \
        if (!(condition)) {                                                           \
            std::cerr << "FAILED " << __FILE__ << ":" << __LINE__ << ": " #condition "\n"; \
            std::exit(1);                                                             \
        }                                                                             \
    } while (0)

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

template <typename F>
static bool rejects(F action)
{
    try {
        action();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

int main()
{
    CHECK(gpa::grade_from_letter(" b+ ")->second == 3.3);
    CHECK(!gpa::grade_from_letter("E"));
    CHECK(!gpa::grade_from_letter(""));

    gpa::Semester semester;
    CHECK(near(semester.gpa(), 0.0));
    semester.add_course("Math", "A", 3);       // 12.0
    semester.add_course("Physics", "B+", 4);   // 13.2
    semester.add_course("English", "C", 2);    //  4.0
    CHECK(semester.total_credits() == 9);
    CHECK(near(semester.total_grade_points(), 29.2));
    CHECK(near(semester.gpa(), 29.2 / 9));

    const auto first = gpa::combine(0.0, 0, semester);
    CHECK(near(first.cgpa(), semester.gpa()));
    const auto later = gpa::combine(3.0, 30, semester);
    CHECK(later.credits == 39);
    CHECK(near(later.cgpa(), (90.0 + 29.2) / 39));

    CHECK(rejects([&] { semester.add_course("X", "Z", 3); }));
    CHECK(rejects([&] { semester.add_course("  ", "A", 3); }));
    CHECK(rejects([&] { semester.add_course("X", "A", 0); }));
    CHECK(rejects([&] { semester.add_course("X", "A", 13); }));
    CHECK(rejects([&] { gpa::combine(4.1, 10, semester); }));
    CHECK(rejects([&] { gpa::combine(3.0, -1, semester); }));
    CHECK(semester.courses().size() == 3);

    std::cout << "All " << checks << " GPA checks passed.\n";
}
