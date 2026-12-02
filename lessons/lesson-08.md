# 08 · Classes, invariants, and composition


Use constructors and private state to preserve a rule across every operation.

## How it works

A class groups data and behavior. A constructor establishes valid initial state. Keep coupled fields private so every public update can preserve the invariant. Use `const` on methods that do not modify the observable object, and `explicit` on single-argument constructors that should require an intentional conversion.

Member objects are initialized in declaration order. Prefer composition for a part-of relationship, and a virtual interface when different implementations need the same runtime contract. Default special members often work when members manage their own resources.

## Run the example

[Source file](../examples/08.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/08.cpp -o lesson
./lesson
```


```cpp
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
```


### Expected output

```text
1 1 0 2
```


## Trace the result

The counter begins at zero, increases to two, then rejects a third increment because two is its limit.

## A mistake to debug

Public mutable fields let callers bypass checked updates. Validation at construction alone cannot preserve an invariant if unrestricted writes remain possible.

## Try it

Extend the example with `reset` and a test for a zero-capacity counter.

[Practice problem P11](../practice/questions.md#p11)
