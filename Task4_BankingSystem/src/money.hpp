// Money is stored as whole cents so that no rounding error can appear.
#pragma once

#include <optional>
#include <string>

namespace money {

using Cents = long long;
constexpr Cents kMax = 100000000000LL;  // 1,000,000,000.00

// Accepts "12", "12.5" or "12.50". Signs, commas and extra decimals are rejected.
std::optional<Cents> parse(const std::string& text);
std::string format(Cents amount);

}  // namespace money
