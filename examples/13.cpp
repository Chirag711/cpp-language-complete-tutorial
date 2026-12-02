#include <iostream>
#include <sstream>

int main() {
    std::istringstream input{"27 nope"};
    int first{};
    if (!(input >> first)) {
        return 1;
    }
    int next{};
    std::cout << first << ' ' << (input >> next ? "valid" : "invalid") << '\n';
}
