#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::vector source{1, 2, 3};
    auto destination = std::move(source);
    source.clear();
    source.push_back(9);
    std::cout << destination.size() << ' ' << source.front() << '\n';
}
