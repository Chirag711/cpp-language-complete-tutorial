#include <iostream>
#include <memory>
#include <utility>

int main() {
    auto owner = std::make_unique<int>(42);
    auto other = std::move(owner);
    std::cout << (owner ? "occupied" : "empty") << ' ' << *other << '\n';
}
