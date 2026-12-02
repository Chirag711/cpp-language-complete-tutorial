#include <iostream>
#include <stdexcept>

class Counter {
public:
    explicit Counter(int limit) : limit_(limit) {
        if (limit < 0) throw std::invalid_argument("negative limit");
    }
    bool increment() {
        if (count_ == limit_) return false;
        ++count_;
        return true;
    }
    int count() const { return count_; }

private:
    int limit_;
    int count_{};
};

int main() {
    Counter counter{2};
    std::cout << counter.increment() << ' ' << counter.increment() << ' '
              << counter.increment() << ' ' << counter.count() << '\n';
}
