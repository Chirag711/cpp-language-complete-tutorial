#include <iostream>

int main() {
    const int total{7};
    const int portions{2};
    std::cout << total / portions << ' ' << total % portions << ' '
              << static_cast<double>(total) / portions << '\n';
}
