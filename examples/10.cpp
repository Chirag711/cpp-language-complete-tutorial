#include <algorithm>
#include <array>
#include <iostream>
#include <string_view>

struct Job { int priority; std::string_view name; };

int main() {
    std::array jobs{Job{2, "Pear"}, Job{1, "Apple"}, Job{2, "Plum"}};
    std::stable_sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        return a.priority < b.priority;
    });
    std::cout << jobs[0].name << ' ' << jobs[1].name << ' ' << jobs[2].name << '\n';
}
