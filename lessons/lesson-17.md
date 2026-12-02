# 17 · Testing, diagnostics, and interfaces


Use invariants, boundary tests, and diagnostic build modes to get reliable results.

## How it works

A compiler warning can reveal suspicious conversions and lifetime errors. Add `-g` for debugger symbols. On compilers and platforms with suitable runtimes, `-fsanitize=address,undefined` checks selected problems on executed paths. ThreadSanitizer is a separate diagnostic build for data races on supported platforms.

Declare shared interfaces in headers with include guards, keep ordinary external definitions in one source, and compile each translation unit. Templates generally need their definitions available where they are instantiated. Include a header in its own implementation to check that the public declaration matches.

## Run the example

[Source file](../examples/17.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/17.cpp -o lesson
./lesson
```


```cpp
#include <cassert>
#include <iostream>

constexpr int larger(int a, int b) { return a < b ? b : a; }

static_assert(larger(-9, -2) == -2);

int main() {
    assert(larger(7, 7) == 7);
    assert(larger(-2, 9) == 9);
    std::cout << "checks passed\n";
}
```


### Expected output

```text
checks passed
```


## Trace the result

The assertions check both equal and different values. The static assertion additionally verifies that the operation works in a constant expression.

## A mistake to debug

`assert` can be compiled out with `NDEBUG`. Use it to check program invariants, with ordinary conditionals for user input and operations with side effects.

## Try it

Write a failing boundary test before changing an earlier example, then run it under a debugger.

[Practice problem P17](../practice/questions.md#p17)
