#include <iostream>
#include <string>
#include <type_traits>
#include <variant>

struct Quantity { int value; };
struct Label { std::string text; };

int main() {
    const std::variant<Quantity, Label> field{Quantity{7}};
    std::visit([](const auto& value) {
        using Type = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<Type, Quantity>) {
            std::cout << "quantity=" << value.value << '\n';
        } else {
            std::cout << "label=" << value.text << '\n';
        }
    }, field);
}
