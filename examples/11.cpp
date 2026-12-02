#include <concepts>
#include <iostream>

template<std::integral T>
constexpr T twice(T value) { return static_cast<T>(value + value); }

static_assert(twice(4) == 8);

int main() {
    std::cout << twice(4) << '\n';
}
