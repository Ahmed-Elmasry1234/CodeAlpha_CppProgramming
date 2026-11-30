#include "money.hpp"

#include <cctype>

namespace money {

std::optional<Cents> parse(const std::string& text)
{
    std::size_t i = 0;
    auto digit = [&] {
        return i < text.size() && std::isdigit(static_cast<unsigned char>(text[i]));
    };
    if (!digit()) {
        return std::nullopt;
    }
    Cents whole = 0;
    while (digit()) {
        whole = whole * 10 + (text[i++] - '0');
        if (whole > kMax / 100) {
            return std::nullopt;
        }
    }
    Cents fraction = 0;
    if (i < text.size() && text[i] == '.') {
        ++i;
        int places = 0;
        while (digit() && places < 2) {
            fraction = fraction * 10 + (text[i++] - '0');
            ++places;
        }
        if (places == 0) {
            return std::nullopt;
        }
        if (places == 1) {
            fraction *= 10;
        }
    }
    const Cents total = whole * 100 + fraction;
    if (i != text.size() || total > kMax) {
        return std::nullopt;
    }
    return total;
}

std::string format(Cents amount)
{
    const Cents cents = amount % 100;
    return std::to_string(amount / 100) + "." + (cents < 10 ? "0" : "") + std::to_string(cents);
}

}  // namespace money
