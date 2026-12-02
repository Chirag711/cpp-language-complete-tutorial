#include <iostream>
#include <numeric>
#include <span>
#include <vector>

int sum(std::span<const int> values) {
    return std::accumulate(values.begin(), values.end(), 0);
}

int main() {
    std::vector values{2, 4, 6};
    values.reserve(12);
    std::cout << "size=" << values.size() << " sum=" << sum(values) << '\n';
}
