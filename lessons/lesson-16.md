# 16 · Threads, locks, and atomics


Make thread ownership and synchronization visible in the code.

## How it works

A data race occurs when conflicting accesses to the same memory location are unordered and at least one access is non-atomic. It is undefined behavior. Use a mutex to protect a multi-field invariant and an RAII lock guard to release the mutex when leaving scope.

An atomic object allows only atomic accesses through its interface. Relaxed fetch-add is sufficient for independent increments when another synchronization operation handles lifetime and observation. `std::jthread` joins on destruction, provided shutdown expectations are part of the caller's contract.

## Run the example

[Source file](../examples/16.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/16.cpp -o lesson
./lesson
```


```cpp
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
```


### Expected output

```text
2000
```


## Trace the result

Both workers add exactly 1,000 to one atomic counter. Leaving the inner scope joins them before the main thread reads 2,000.

## A mistake to debug

Writing through two shared non-atomic aliases can race even when each thread only uses its own copy of the pointer. Pointer copying does not copy the pointee.

## Try it

Change the example to use two disjoint accumulators, each written by one worker and read after its join.

[Practice problem P11](../practice/questions.md#p11)
