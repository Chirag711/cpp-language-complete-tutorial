#include <atomic>
#include <iostream>
#include <thread>

int main() {
    std::atomic<int> count{};
    auto work = [&count] {
        for (int i = 0; i < 1000; ++i) count.fetch_add(1, std::memory_order_relaxed);
    };
    {
        std::jthread first{work};
        std::jthread second{work};
    }
    std::cout << count.load(std::memory_order_relaxed) << '\n';
}
