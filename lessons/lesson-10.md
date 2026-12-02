# 10 · Algorithms, lambdas, and ordering


Apply library algorithms with a clear comparator and appropriate iterator range.

## How it works

Most standard algorithms work on a half-open interval `[first,last)`. A lambda can capture state by value or by reference. References captured for an immediate synchronous call are safe while their objects remain alive. A stored callback needs an explicit lifetime decision.

Sorting requires a strict weak ordering. Equivalent keys compare false in both directions. `std::stable_sort` keeps the relative order of equivalent elements. Tie-break on a second field when that second field is part of the intended ordering.

## Run the example

[Source file](../examples/10.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/10.cpp -o lesson
./lesson
```


```cpp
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
```


### Expected output

```text
Apple Pear Plum
```


## Trace the result

Priority 1 comes first. Both priority-2 records retain their input order, with Pear before Plum.

## A mistake to debug

A predicate using `a.priority <= b.priority` says an item is less than itself. Use strict comparisons and test equal keys.

## Try it

Implement descending priority while preserving arrival order for equal values.

[Practice problem P08](../practice/questions.md#p08)
