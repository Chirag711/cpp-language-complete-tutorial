#include <algorithm>
#include <array>
#include <cassert>
#include <cctype>
#include <charconv>
#include <iostream>
#include <list>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

// P01
int area(int width, int height) {
    return width * height;
}

// P02
std::array<unsigned, 3> duration(unsigned seconds) {
    return {seconds / 3600, (seconds % 3600) / 60, seconds % 60};
}

// P03
bool prime(int number) {
    if (number < 2) return false;
    for (int divisor = 2; divisor <= number / divisor; ++divisor) {
        if (number % divisor == 0) return false;
    }
    return true;
}

// P04
unsigned gcd(unsigned a, unsigned b) {
    while (b != 0) {
        const unsigned remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

// P05
std::vector<int> rotate(std::vector<int> values, std::size_t steps) {
    if (!values.empty()) {
        const auto cut = static_cast<std::vector<int>::difference_type>(steps % values.size());
        std::rotate(values.begin(), values.begin() + cut, values.end());
    }
    return values;
}

// P06
bool palindrome(std::string_view text) {
    std::size_t left = 0;
    std::size_t right = text.size();
    while (left < right) {
        const auto a = static_cast<unsigned char>(text[left]);
        const auto b = static_cast<unsigned char>(text[right - 1]);
        if (!std::isalnum(a)) ++left;
        else if (!std::isalnum(b)) --right;
        else {
            if (std::tolower(a) != std::tolower(b)) return false;
            ++left;
            --right;
        }
    }
    return true;
}

// P07
using Counts = std::unordered_map<std::string, std::size_t>;

Counts frequencies(const std::vector<std::string>& words) {
    Counts counts;
    for (const auto& word : words) ++counts[word];
    return counts;
}

// P08
using Job = std::pair<int, std::string>;

std::vector<Job> order_jobs(std::vector<Job> jobs) {
    std::stable_sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        return a.first < b.first;
    });
    return jobs;
}

// P09
std::optional<int> parse_field(std::string_view text) {
    if (text.empty()) return std::nullopt;
    int number{};
    const auto end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, number);
    if (parsed.ec != std::errc{} || parsed.ptr != end || number < -32768 || number > 32767) {
        return std::nullopt;
    }
    return number;
}

// P10
std::vector<std::pair<int, int>> adjacent(const std::vector<int>& values) {
    std::vector<std::pair<int, int>> pairs;
    for (std::size_t i = 1; i < values.size(); ++i) {
        pairs.emplace_back(values[i - 1], values[i]);
    }
    return pairs;
}

// P11
class BoundedCounter {
public:
    explicit BoundedCounter(int limit) : limit_(limit) {
        if (limit < 0) throw std::invalid_argument("negative limit");
    }

    bool increment() {
        if (value_ == limit_) return false;
        ++value_;
        return true;
    }

    int value() const { return value_; }

private:
    int limit_;
    int value_{};
};

// P12
std::vector<int> merge_runs(const std::vector<int>& left, const std::vector<int>& right) {
    std::vector<int> result;
    auto a = left.begin();
    auto b = right.begin();
    while (a != left.end() && b != right.end()) {
        if (*a <= *b) result.push_back(*a++);
        else result.push_back(*b++);
    }
    result.insert(result.end(), a, left.end());
    result.insert(result.end(), b, right.end());
    return result;
}

// P13
std::size_t lower_bound(const std::vector<int>& values, int key) {
    std::size_t low = 0;
    std::size_t high = values.size();
    while (low < high) {
        const auto middle = low + (high - low) / 2;
        if (values[middle] < key) low = middle + 1;
        else high = middle;
    }
    return low;
}

// P14
int max_subarray(const std::vector<int>& values) {
    if (values.empty()) throw std::invalid_argument("expected a nonempty sequence");
    int ending = values.front();
    int best = ending;
    for (std::size_t i = 1; i < values.size(); ++i) {
        ending = std::max(values[i], ending + values[i]);
        best = std::max(best, ending);
    }
    return best;
}

// P15
int shortest_hops(const std::vector<std::vector<std::size_t>>& graph,
                  std::size_t source, std::size_t target) {
    std::queue<std::size_t> pending;
    std::vector distance(graph.size(), -1);
    distance[source] = 0;
    pending.push(source);
    while (!pending.empty()) {
        const auto node = pending.front();
        pending.pop();
        if (node == target) return distance[node];
        for (const auto next : graph[node]) {
            if (distance[next] == -1) {
                distance[next] = distance[node] + 1;
                pending.push(next);
            }
        }
    }
    return -1;
}

// P16
bool balanced(std::string_view text) {
    std::vector<char> pending;
    for (char character : text) {
        if (character == '(' || character == '[' || character == '{') {
            pending.push_back(character);
            continue;
        }
        char required;
        switch (character) {
            case ')': required = '('; break;
            case ']': required = '['; break;
            case '}': required = '{'; break;
            default: return false;
        }
        if (pending.empty() || pending.back() != required) return false;
        pending.pop_back();
    }
    return pending.empty();
}

// P17
std::size_t longest_unique(std::string_view text) {
    std::array<std::size_t, 128> after{};
    std::size_t left = 0;
    std::size_t best = 0;
    for (std::size_t right = 0; right < text.size(); ++right) {
        const auto key = static_cast<unsigned char>(text[right]);
        left = std::max(left, after[key]);
        best = std::max(best, right + 1 - left);
        after[key] = right + 1;
    }
    return best;
}

// P18
std::vector<std::string> top_words(const std::vector<std::string>& words, std::size_t k) {
    const auto counts = frequencies(words);
    std::vector<std::string> keys;
    for (const auto& entry : counts) keys.push_back(entry.first);
    std::sort(keys.begin(), keys.end(), [&counts](const std::string& a, const std::string& b) {
        if (counts.at(a) != counts.at(b)) return counts.at(a) > counts.at(b);
        return a < b;
    });
    if (keys.size() > k) keys.resize(k);
    return keys;
}

// P19
using Interval = std::pair<int, int>;

std::vector<Interval> merge_intervals(std::vector<Interval> intervals) {
    std::sort(intervals.begin(), intervals.end());
    std::vector<Interval> result;
    for (const auto& [first, last] : intervals) {
        if (result.empty() || first > result.back().second) result.emplace_back(first, last);
        else result.back().second = std::max(result.back().second, last);
    }
    return result;
}

// P20
class Lru {
public:
    explicit Lru(std::size_t capacity) : capacity_(capacity) {}
    Lru(const Lru&) = delete;
    Lru& operator=(const Lru&) = delete;

    std::optional<int> get(int key) {
        const auto position = index_.find(key);
        if (position == index_.end()) return std::nullopt;
        entries_.splice(entries_.begin(), entries_, position->second);
        return position->second->second;
    }

    void put(int key, int value) {
        if (capacity_ == 0) return;
        const auto position = index_.find(key);
        if (position != index_.end()) {
            position->second->second = value;
            entries_.splice(entries_.begin(), entries_, position->second);
            return;
        }
        entries_.emplace_front(key, value);
        try {
            index_.emplace(key, entries_.begin());
        } catch (...) {
            entries_.pop_front();
            throw;
        }
        if (entries_.size() > capacity_) {
            index_.erase(entries_.back().first);
            entries_.pop_back();
        }
    }

private:
    using Entries = std::list<std::pair<int, int>>;
    std::size_t capacity_;
    Entries entries_;
    std::unordered_map<int, Entries::iterator> index_;
};

// TESTS
int main() {
    assert(area(7,4) == 28 && area(0,4) == 0);
    assert((duration(3661) == std::array{1u,1u,1u}));
    assert((duration(3599) == std::array{0u,59u,59u}));
    assert((duration(0) == std::array{0u,0u,0u}));
    assert(!prime(-7) && !prime(1) && prime(2) && prime(29) && !prime(25));
    assert(gcd(48,18) == 6 && gcd(0,7) == 7 && gcd(0,0) == 0);
    assert((rotate({1,2,3,4,5},7) == std::vector{3,4,5,1,2}));
    assert(rotate({},7).empty());
    assert(palindrome("A man, a plan, a canal: Panama!") && palindrome(""));
    assert(!palindrome("ab"));
    assert((frequencies({"pear","apple","apple"}) == Counts{{"apple",2},{"pear",1}}));
    assert(frequencies({}).empty());
    assert((order_jobs({{2,"Pear"},{1,"Apple"},{2,"Plum"}}) ==
            std::vector<Job>{{1,"Apple"},{2,"Pear"},{2,"Plum"}}));
    assert(parse_field("-32768") == -32768 && parse_field("42") == 42);
    assert(!parse_field("+1") && !parse_field("1x") && !parse_field("32768") && !parse_field(""));
    assert((adjacent({2,4,6}) == std::vector{std::pair{2,4},std::pair{4,6}}));
    assert(adjacent({2}).empty());
    BoundedCounter counter{2};
    assert(counter.increment() && counter.increment() && !counter.increment());
    assert(counter.value() == 2 && !BoundedCounter{0}.increment());
    assert((merge_runs({1,3,8},{2,3}) == std::vector{1,2,3,3,8}));
    assert((merge_runs({}, {1}) == std::vector{1}));
    assert(lower_bound({1,3,3,8},3) == 1 && lower_bound({1,3,3,8},9) == 4);
    assert(lower_bound({}, 9) == 0);
    assert(max_subarray({-8,-3,-5}) == -3 && max_subarray({-2,1,-3,4,-1,2,1,-5,4}) == 6);
    const std::vector<std::vector<std::size_t>> graph{{1,2},{3},{0,3},{},{}};
    assert(shortest_hops(graph,0,3) == 2 && shortest_hops(graph,0,4) == -1);
    assert(shortest_hops(graph,4,4) == 0);
    assert(balanced("([]{})") && balanced("") && !balanced("([)]"));
    assert(!balanced("]") && !balanced("x"));
    assert(longest_unique("abba") == 2 && longest_unique("abcabcbb") == 3);
    assert(longest_unique("") == 0);
    assert((top_words({"a","b","b","c","c","a","d"},2) == std::vector<std::string>{"a","b"}));
    assert(top_words({"a"},0).empty());
    assert((merge_intervals({{7,8},{1,3},{3,5}}) == std::vector<Interval>{{1,5},{7,8}}));
    assert(merge_intervals({}).empty());
    Lru cache{2};
    cache.put(1,10);
    cache.put(2,20);
    assert(cache.get(1) == 10);
    cache.put(3,30);
    assert(!cache.get(2) && cache.get(3) == 30);
    cache.put(1,11);
    assert(cache.get(1) == 11);
    Lru disabled{0};
    disabled.put(1,2);
    assert(!disabled.get(1));
    std::cout << "All practice checks passed\n";
}
