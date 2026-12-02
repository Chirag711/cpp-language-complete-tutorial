# 12 · Move semantics and value categories


Transfer owned resources and understand when copies still occur.

## How it works

`std::move` casts an expression to an rvalue form that permits move overloads. The cast itself transfers nothing. A move constructor or assignment can steal storage, provided the type defines an appropriate move operation.

Standard library objects generally remain valid after move with unspecified value unless their contract promises more. Operations such as assignment, destruction, and `clear` work when their preconditions hold. The Rule of Zero uses resource-managing members so the compiler can generate ordinary ownership operations.

## Run the example

[Source file](../examples/12.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/12.cpp -o lesson
./lesson
```


```cpp
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::vector source{1, 2, 3};
    auto destination = std::move(source);
    source.clear();
    source.push_back(9);
    std::cout << destination.size() << ' ' << source.front() << '\n';
}
```


### Expected output

```text
3 9
```


## Trace the result

The destination receives the three original integers. The moved-from vector is cleared and reused for a new value without assuming what it initially contained.

## A mistake to debug

Moving from a `const` object usually cannot bind to an ordinary `T&&` move overload, which can select a copy instead. Let by-value returns use copy elision where applicable.

## Try it

Compare moving a `std::unique_ptr` with moving a `std::string` and document their different postconditions.

[Practice problem P05](../practice/questions.md#p05)
