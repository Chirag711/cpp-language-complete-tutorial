#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>

std::uint32_t from_big_endian(const std::array<std::byte, 4>& bytes) {
    std::uint32_t value{};
    for (const auto byte : bytes) {
        value = (value << 8) | std::to_integer<std::uint32_t>(byte);
    }
    return value;
}

int main() {
    const std::array bytes{std::byte{0}, std::byte{1}, std::byte{2}, std::byte{3}};
    std::cout << from_big_endian(bytes) << '\n';
}
