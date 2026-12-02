#include <charconv>
#include <iostream>
#include <optional>
#include <string_view>

std::optional<int> parse(std::string_view text) {
    if (text.empty()) return std::nullopt;
    int number{};
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, number);
    if (result.ec != std::errc{} || result.ptr != end) return std::nullopt;
    return number;
}

int main() {
    std::cout << parse("42").value() << '\n';
    std::cout << (parse("42x") ? "valid" : "invalid") << '\n';
}
