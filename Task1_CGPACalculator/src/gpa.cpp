#include "gpa.hpp"

#include <cctype>
#include <stdexcept>

namespace gpa {

const std::vector<std::pair<std::string, double>>& grade_scale()
{
    // Change this table if your university uses different points.
    static const std::vector<std::pair<std::string, double>> scale = {
        {"A+", 4.0}, {"A", 4.0}, {"A-", 3.7}, {"B+", 3.3}, {"B", 3.0}, {"B-", 2.7},
        {"C+", 2.3}, {"C", 2.0}, {"C-", 1.7}, {"D+", 1.3}, {"D", 1.0}, {"F", 0.0}};
    return scale;
}

std::optional<std::pair<std::string, double>> grade_from_letter(const std::string& letter)
{
    std::string upper;
    for (char c : letter) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            upper += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
    }
    for (const auto& grade : grade_scale()) {
        if (grade.first == upper) {
            return grade;
        }
    }
    return std::nullopt;
}

void Semester::add_course(const std::string& name, const std::string& letter, int credit_hours)
{
    if (name.find_first_not_of(" \t") == std::string::npos) {
        throw std::invalid_argument("The course name is empty.");
    }
    const auto grade = grade_from_letter(letter);
    if (!grade) {
        throw std::invalid_argument("Unknown grade: " + letter);
    }
    if (credit_hours < kMinCredits || credit_hours > kMaxCredits) {
        throw std::invalid_argument("Credit hours are out of range.");
    }
    courses_.push_back({name, grade->first, grade->second, credit_hours});
}

int Semester::total_credits() const
{
    int total = 0;
    for (const auto& course : courses_) {
        total += course.credit_hours;
    }
    return total;
}

double Semester::total_grade_points() const
{
    double total = 0.0;
    for (const auto& course : courses_) {
        total += course.points * course.credit_hours;
    }
    return total;
}

double Semester::gpa() const
{
    const int credits = total_credits();
    return credits > 0 ? total_grade_points() / credits : 0.0;
}

Cumulative combine(double previous_cgpa, int previous_credits, const Semester& semester)
{
    if (previous_credits < 0 || !(previous_cgpa >= 0.0 && previous_cgpa <= 4.0)) {
        throw std::invalid_argument("The earlier CGPA or credit hours are out of range.");
    }
    return {previous_credits + semester.total_credits(),
            previous_cgpa * previous_credits + semester.total_grade_points()};
}

}  // namespace gpa
