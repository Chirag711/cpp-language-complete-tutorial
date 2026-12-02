#include <array>
#include <iostream>
#include <ranges>

int main() {
    const std::array values{1, 2, 3, 4};
    auto squares = values | std::views::filter([](int n) { return n % 2 == 0; })
                          | std::views::transform([](int n) { return n * n; });
    bool first = true;
    for (int value : squares) {
        if (!first) std::cout << ' ';
        std::cout << value;
        first = false;
    }
    std::cout << '\n';
}
