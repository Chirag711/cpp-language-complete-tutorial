#include <iostream>

bool prime(unsigned n) {
    if (n < 2) return false;
    for (unsigned d = 2; d <= n / d; ++d) {
        if (n % d == 0) return false;
    }
    return true;
}

int main() {
    for (const unsigned value : {9u, 11u}) {
        std::cout << value << ": " << (prime(value) ? "prime" : "composite") << '\n';
    }
}
