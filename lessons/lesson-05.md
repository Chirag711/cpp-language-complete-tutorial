# 05 · Arrays, vectors, and spans


Distinguish owning contiguous storage from a non-owning view.

## How it works

`std::array<T,N>` has a size fixed at compile time. `std::vector<T>` grows and owns its elements. Its capacity is the reserved storage, and its size is the number of live elements. `reserve` can change capacity without changing size.

`std::span<T>` observes a contiguous range using a pointer and a count. It does not extend the lifetime of the original data. Use `std::span<const T>` for a read-only view. Indexes belong to `[0,size())`. `at` can check a vector index and throw for an invalid value.

## Run the example

[Source file](../examples/05.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/05.cpp -o lesson
./lesson
```


```cpp
#include <iostream>
#include <numeric>
#include <span>
#include <vector>

int sum(std::span<const int> values) {
    return std::accumulate(values.begin(), values.end(), 0);
}

int main() {
    std::vector values{2, 4, 6};
    values.reserve(12);
    std::cout << "size=" << values.size() << " sum=" << sum(values) << '\n';
}
```


### Expected output

```text
size=3 sum=12
```


## Trace the result

Reserving space for twelve elements preserves the three existing values. A span then sees exactly three elements, whose sum is 12.

## A mistake to debug

A vector reallocation invalidates all its old pointers, references, iterators, and spans. A push without reallocation still invalidates the old end iterator. Recreate the view when structural changes can affect it.

## Try it

Write a function that rotates a mutable span left by one position and handles empty input.

[Practice problem P05](../practice/questions.md#p05)
