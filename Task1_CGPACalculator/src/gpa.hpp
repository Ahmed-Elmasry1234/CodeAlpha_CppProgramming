// Grade point average calculation on a 4.0 scale.
#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace gpa {

struct Course {
    std::string name;
    std::string letter;
    double points;       // grade points for one credit hour
    int credit_hours;
};

// The letter grades and their points, from best to worst.
const std::vector<std::pair<std::string, double>>& grade_scale();

// Accepts a letter grade in upper or lower case, for example "b+".
std::optional<std::pair<std::string, double>> grade_from_letter(const std::string& letter);

class Semester {
public:
    static constexpr int kMinCredits = 1;
    static constexpr int kMaxCredits = 12;

    // Throws std::invalid_argument for an unknown grade, empty name or bad credits.
    void add_course(const std::string& name, const std::string& letter, int credit_hours);

    const std::vector<Course>& courses() const { return courses_; }
    int total_credits() const;
    double total_grade_points() const;   // sum of points x credit hours
    double gpa() const;                  // 0 when there are no courses

private:
    std::vector<Course> courses_;
};

struct Cumulative {
    int credits;
    double grade_points;
    double cgpa() const { return credits > 0 ? grade_points / credits : 0.0; }
};

// Adds this semester to earlier results given as (CGPA, completed credit hours).
// Throws std::invalid_argument when the earlier values are out of range.
Cumulative combine(double previous_cgpa, int previous_credits, const Semester& semester);

}  // namespace gpa
