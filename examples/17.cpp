#include <cassert>
#include <iostream>

constexpr int larger(int a, int b) { return a < b ? b : a; }

static_assert(larger(-9, -2) == -2);

int main() {
    assert(larger(7, 7) == 7);
    assert(larger(-2, 9) == 9);
    std::cout << "checks passed\n";
}
