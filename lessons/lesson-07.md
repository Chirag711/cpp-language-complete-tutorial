# 07 · Pointers, ownership, and RAII


Manage ownership explicitly and let scope release resources.

## How it works

A pointer can be null and can observe another object without owning it. A reference normally represents a required existing object. Use `std::unique_ptr<T>` for exclusive ownership and `std::shared_ptr<T>` only when independent owners must jointly extend a lifetime. A weak pointer observes a shared object without keeping it alive.

Resource acquisition is initialization, or RAII, ties a resource to an object's lifetime. The destructor releases the resource on a normal return and while unwinding from an exception. Standard containers, file streams, smart pointers, and lock guards implement this pattern.

## Run the example

[Source file](../examples/07.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/07.cpp -o lesson
./lesson
```


```cpp
#include <iostream>
#include <memory>
#include <utility>

int main() {
    auto owner = std::make_unique<int>(42);
    auto other = std::move(owner);
    std::cout << (owner ? "occupied" : "empty") << ' ' << *other << '\n';
}
```


### Expected output

```text
empty 42
```


## Trace the result

The owner owns one integer. Moving it transfers ownership to `other`, and the original unique pointer becomes empty.

## A mistake to debug

Two shared pointers constructed separately from the same raw owning pointer can both try to delete it. Copy the same shared pointer or create it with `make_shared`.

## Try it

Allocate an object that logs its destruction and test both a return and a thrown exception.

[Practice problem P20](../practice/questions.md#p20)
