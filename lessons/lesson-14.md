# 14 · Ranges, views, and composition


Compose lazy transformations and understand their lifetime and iteration costs.

## How it works

C++20 range adaptors express a pipeline of iteration. `views::filter` yields elements matching a predicate. `views::transform` calculates a result when an element is read. A range view can borrow from another object, so keep the underlying storage alive and avoid invalidating its iterators.

Lazy evaluation can avoid intermediate allocations. It can also rerun transformations when traversed again. Keep predicates and transforms free of surprising side effects. Materialize results when you need independent ownership or several passes over expensive work.

## Run the example

[Source file](../examples/14.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/14.cpp -o lesson
./lesson
```


```cpp
#include <array>
#include <iostream>
#include <ranges>

int main() {
    const std::array values{1, 2, 3, 4};
    auto squares = values | std::views::filter([](int n) { return n % 2 == 0; })
                          | std::views::transform([](int n) { return n * n; });
    bool first = true;
    for (int value : squares) {
        if (!first) std::cout << ' ';
        std::cout << value;
        first = false;
    }
    std::cout << '\n';
}
```


### Expected output

```text
4 16
```


## Trace the result

The filter selects 2 and 4. Each value is squared at iteration, so only 4 and 16 are printed.

## A mistake to debug

Do not assume indexing is supported after filtering. Reaching the next selected element may require scanning several underlying elements.

## Try it

Add a transform that converts each square to text, then materialize results in a vector.

[Practice problem P10](../practice/questions.md#p10)
