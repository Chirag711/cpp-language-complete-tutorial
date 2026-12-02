# Worked answers


Each solution includes its reasoning and executable code. Run the suite from the repository root using `python tools/check.py`.

## P01

**Rectangle area.** A rectangle has height rows of width unit squares. Multiplication counts the total directly. The domain bound makes the largest result 1,000,000.

O(1) time and space.

```cpp
int area(int width, int height) {
    return width * height;
}
```


[Open full solution file](../practice/solutions.cpp#L17) · [Question](questions.md#p01)

## P02

**Split a duration.** A quotient counts whole units. After dividing by 3600, only the remainder can contribute to minutes. Using modulo 60 leaves seconds in [0, 60).

O(1) time and space for fixed-width inputs.

```cpp
std::array<unsigned, 3> duration(unsigned seconds) {
    return {seconds / 3600, (seconds % 3600) / 60, seconds % 60};
}
```


[Open full solution file](../practice/solutions.cpp#L22) · [Question](questions.md#p02)

## P03

**Prime check.** Any composite positive number has a factor at most its square root. Trial division rejects it at the first zero remainder. Testing through the square root handles perfect squares. Use `d <= n / d` to avoid multiplying the candidate divisor.

O(sqrt(n)) divisibility tests and O(1) extra storage.

```cpp
bool prime(int number) {
    if (number < 2) return false;
    for (int divisor = 2; divisor <= number / divisor; ++divisor) {
        if (number % divisor == 0) return false;
    }
    return true;
}
```


[Open full solution file](../practice/solutions.cpp#L27) · [Question](questions.md#p03)

## P04

**Greatest common divisor.** From a = qb + r, any divisor common to a and b divides r, and any divisor common to b and r divides a. Each step shrinks the second argument until it is zero.

O(log(min(a,b))) steps when both inputs are positive, O(1) iterative storage.

```cpp
unsigned gcd(unsigned a, unsigned b) {
    while (b != 0) {
        const unsigned remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}
```


[Open full solution file](../practice/solutions.cpp#L36) · [Question](questions.md#p04)

## P05

**Rotate left.** Only the remainder of k divided by the sequence length matters. Copy the suffix starting at that offset followed by the old prefix. This leaves the input untouched. This implementation applies std::rotate to a local copy.

O(n) time and O(n) output storage.

```cpp
std::vector<int> rotate(std::vector<int> values, std::size_t steps) {
    if (!values.empty()) {
        const auto cut = static_cast<std::vector<int>::difference_type>(steps % values.size());
        std::rotate(values.begin(), values.begin() + cut, values.end());
    }
    return values;
}
```


[Open full solution file](../practice/solutions.cpp#L46) · [Question](questions.md#p05)

## P06

**ASCII palindrome.** Skip ignored bytes on the appropriate side. When both characters are relevant, compare lowercase forms, then shrink the remaining interval. Any mismatch disproves the palindrome. Pass values to `<cctype>` functions through `unsigned char`.

O(n) time and O(1) working storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L55) · [Question](questions.md#p06)

## P07

**Frequency map.** Preserve the invariant that each stored count equals the number of its appearances in the processed prefix. Increment only the bucket for the current token. Use `std::unordered_map` with a count initialized by `operator[]`.

O(n) expected time and O(u) storage with hashing for u distinct keys, excluding string hashing costs.

```cpp
using Counts = std::unordered_map<std::string, std::size_t>;

Counts frequencies(const std::vector<std::string>& words) {
    Counts counts;
    for (const auto& word : words) ++counts[word];
    return counts;
}
```


[Open full solution file](../practice/solutions.cpp#L73) · [Question](questions.md#p07)

## P08

**Stable priority order.** Stable sorting preserves relative order among equivalent keys. Comparing names as a tie-break would change the contract. Copy the sequence if the caller retains ownership of its original order. Use `std::stable_sort` and a comparator containing `<`.

O(n log n) comparisons for ordinary stable merge-style sorting. Output storage is O(n).

```cpp
using Job = std::pair<int, std::string>;

std::vector<Job> order_jobs(std::vector<Job> jobs) {
    std::stable_sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        return a.first < b.first;
    });
    return jobs;
}
```


[Open full solution file](../practice/solutions.cpp#L82) · [Question](questions.md#p08)

## P09

**Strict numeric field.** A parser that accepts a numeric prefix alone would accept entries such as 1x. Check every relevant character or require the library parser to consume the full input, then check the application range. Use `std::from_chars`, inspect both its error and end pointer.

O(n) time. Working space depends on the parser and string representation.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L92) · [Question](questions.md#p09)

## P10

**Adjacent pairs.** The pair ending at position i has left element i-1 and right element i. The bounds ensure both exist. Every index other than zero yields exactly one pair.

O(n) time and O(n) output storage.

```cpp
std::vector<std::pair<int, int>> adjacent(const std::vector<int>& values) {
    std::vector<std::pair<int, int>> pairs;
    for (std::size_t i = 1; i < values.size(); ++i) {
        pairs.emplace_back(values[i - 1], values[i]);
    }
    return pairs;
}
```


[Open full solution file](../practice/solutions.cpp#L104) · [Question](questions.md#p10)

## P11

**Bounded counter.** With 0 <= count <= limit initially and an update allowed only when count < limit, every successful increment preserves the invariant. A rejection changes nothing. Use a class with private state and reject negative capacity in the constructor.

O(1) time per increment and O(1) storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L113) · [Question](questions.md#p11)

## P12

**Merge sorted runs.** Each step consumes exactly one item. When a run is exhausted, the other run's remainder is already ordered. Taking from the left at ties preserves conceptual identity across equal keys.

O(n+m) time and O(n+m) output storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L133) · [Question](questions.md#p12)

## P13

**Lower bound.** When the midpoint is smaller, exclude it and everything before it. Otherwise it may be the answer, so move the upper boundary to it. The final empty interval has one insertion position.

O(log n) time and O(1) space.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L147) · [Question](questions.md#p13)

## P14

**Maximum subarray.** The best span ending here either starts here or extends the best span ending at the previous element. Compare both and track the best seen. Initializing from the first element preserves all-negative answers.

O(n) time and O(1) working storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L159) · [Question](questions.md#p14)

## P15

**Shortest unweighted path.** Breadth-first search handles all vertices at depth d before any at depth d+1. The first recorded distance is therefore minimal. Marking on discovery prevents duplication even in cycles.

O(V+E) time and O(V) additional storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L171) · [Question](questions.md#p15)

## P16

**Balanced brackets.** The most recent unmatched opening must match the current closer. Failure occurs on an empty stack or wrong opener. Remaining openings at the end also mean failure.

O(n) time and O(n) worst-case storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L192) · [Question](questions.md#p16)

## P17

**Longest unique window.** Track the latest position of each character. Advance the left end only if the prior position is still within the current window. Never move the left boundary backward. A 128-entry array can remember the boundary after each latest ASCII occurrence.

O(n) time with constant alphabet storage for ASCII.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L213) · [Question](questions.md#p17)

## P18

**Top frequencies.** Frequency descending and name ascending define a deterministic result independent of hash-table iteration order. Slicing or stopping at k leaves at most the requested number of keys.

O(n + u log u) expected time and O(u) storage for u distinct keys, excluding string comparison and hashing costs.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L227) · [Question](questions.md#p18)

## P19

**Merge closed intervals.** After sorting, the output is a list of ordered, non-overlapping intervals. Extend its final interval for overlapping input, preserving the larger end. Otherwise append a new interval.

O(n log n) time and O(n) output storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L240) · [Question](questions.md#p19)

## P20

**Least recently used cache.** Keep entries ordered from most recent to least recent, or the reverse if using an access-ordered map. Promotion changes recency but preserves count. Eviction ensures the visible cache holds at most its configured capacity when the operation returns. Use a `std::list` of entries and an `unordered_map` from key to list iterator. Splicing preserves the iterator.

O(1) expected time per operation using hashing and linked recency, with O(capacity) storage.

```cpp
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
```


[Open full solution file](../practice/solutions.cpp#L253) · [Question](questions.md#p20)
