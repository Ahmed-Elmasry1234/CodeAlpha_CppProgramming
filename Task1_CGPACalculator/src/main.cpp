#include <iomanip>
#include <iostream>

#include "console.hpp"
#include "gpa.hpp"

namespace {

void print_report(const gpa::Semester& semester, const gpa::Cumulative& total)
{
    std::cout << "\n" << std::left << std::setw(28) << "Course" << std::setw(8) << "Grade"
              << std::setw(8) << "Points" << std::setw(9) << "Credits" << "Grade points\n";
    std::cout << std::fixed << std::setprecision(2);
    for (const auto& c : semester.courses()) {
        std::cout << std::setw(28) << c.name << std::setw(8) << c.letter << std::setw(8)
                  << c.points << std::setw(9) << c.credit_hours << c.points * c.credit_hours
                  << "\n";
    }
    std::cout << "\nSemester credit hours : " << semester.total_credits()
              << "\nSemester grade points : " << semester.total_grade_points()
              << "\nSemester GPA          : " << semester.gpa()
              << "\nTotal credit hours    : " << total.credits
              << "\nCumulative GPA (CGPA) : " << total.cgpa() << "\n";
}

bool run()
{
    std::cout << "=== CGPA Calculator (4.0 scale) ===\nGrades:";
    for (const auto& grade : gpa::grade_scale()) {
        std::cout << " " << grade.first << "=" << grade.second;
    }
    std::cout << "\n\n";

    const auto count = console::number<int>("Number of courses this semester: ", 1, 20);
    if (!count) {
        return false;
    }
    gpa::Semester semester;
    for (int i = 1; i <= *count; ++i) {
        std::cout << "\nCourse " << i << "\n";
        auto name = console::line("  Name (Enter for default): ");
        if (!name) {
            return false;
        }
        if (name->find_first_not_of(" \t") == std::string::npos) {
            name = "Course " + std::to_string(i);
        }
        std::optional<std::string> grade;
        while ((grade = console::line("  Grade: ")) && !gpa::grade_from_letter(*grade)) {
            std::cout << "  Use one of the grades listed above.\n";
        }
        if (!grade) {
            return false;
        }
        const auto credits = console::number<int>("  Credit hours: ", gpa::Semester::kMinCredits,
                                                  gpa::Semester::kMaxCredits);
        if (!credits) {
            return false;
        }
        semester.add_course(*name, *grade, *credits);
    }

    std::cout << "\nEarlier semesters (enter 0 credit hours if this is your first).\n";
    const auto previous_credits = console::number<int>("Completed credit hours before: ", 0, 400);
    if (!previous_credits) {
        return false;
    }
    double previous_cgpa = 0.0;
    if (*previous_credits > 0) {
        const auto value = console::number<double>("CGPA before this semester: ", 0.0, 4.0);
        if (!value) {
            return false;
        }
        previous_cgpa = *value;
    }
    print_report(semester, gpa::combine(previous_cgpa, *previous_credits, semester));
    return true;
}

}  // namespace

int main()
{
    if (!run()) {
        std::cout << "\nInput ended before the calculation was complete.\n";
        return 1;
    }
    return 0;
}
