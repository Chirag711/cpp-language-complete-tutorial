# 02 · Types, expressions, and checked arithmetic


Use initialization, integer division, scoped enums, and overflow checks.

## How it works

Initialize values with braces to reject many narrowing conversions. `auto` deduces a type from an initializer. `const` prevents changes through that name. `enum class` scopes enumerator names and avoids implicit integer conversion.

Integer division discards the fractional part toward zero. Evaluate `static_cast<double>(a) / b` when the intended operation is fractional. Signed overflow has undefined behavior, while unsigned arithmetic wraps modulo the size of its range. Convert consciously when using signed numbers with container sizes.

## Run the example

[Source file](../examples/02.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/02.cpp -o lesson
./lesson
```


```cpp
#include <iostream>

int main() {
    const int total{7};
    const int portions{2};
    std::cout << total / portions << ' ' << total % portions << ' '
              << static_cast<double>(total) / portions << '\n';
}
```


### Expected output

```text
3 1 3.5
```


## Trace the result

For 7 and 2, integer division produces quotient 3 and remainder 1. Converting the first operand changes the type of the operation and produces 3.5.

## A mistake to debug

Computing a signed sum and then checking whether it overflowed is too late. For positive `b`, test `a <= std::numeric_limits<int>::max() - b` before adding.

## Try it

Add a checked subtraction with tests at both integer limits.

[Practice problem P02](../practice/questions.md#p02)
