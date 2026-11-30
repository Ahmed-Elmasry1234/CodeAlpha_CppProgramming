// Safe line-based console input. Each function returns std::nullopt when input ends.
#pragma once

#include <cmath>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>

namespace console {

inline std::optional<std::string> line(const std::string& prompt)
{
    std::cout << prompt << std::flush;
    std::string text;
    if (!std::getline(std::cin, text)) {
        return std::nullopt;
    }
    if (!text.empty() && text.back() == '\r') {
        text.pop_back();
    }
    return text;
}

// Parses the whole text as a number; trailing characters are rejected.
template <typename Number>
std::optional<Number> parse(const std::string& text)
{
    std::istringstream stream(text);
    Number value{};
    if (!(stream >> value) || !(stream >> std::ws).eof()) {
        return std::nullopt;
    }
    return value;
}

template <typename Number>
std::optional<Number> number(const std::string& prompt, Number min, Number max)
{
    while (auto text = line(prompt)) {
        auto value = parse<Number>(*text);
        if (value && *value >= min && *value <= max) {
            return value;
        }
        std::cout << "Enter a number from " << min << " to " << max << ".\n";
    }
    return std::nullopt;
}

}  // namespace console
