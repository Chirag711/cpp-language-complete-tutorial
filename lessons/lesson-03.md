# 03 · Conditions, loops, and invariants


Derive control flow by tracking what is true before every iteration.

## How it works

`if`, `switch`, and conditional expressions select a path. `&&` and `||` short-circuit. Have each `case` exit explicitly or document intentional fallthrough with `[[fallthrough]]`. `for` suits bounded progress, while `while` can react to state or input.

For trial division, if `n` is composite, one factor is at most its square root. Use `d <= n / d` to express this without overflowing `d * d`. At loop entry all smaller candidates have been ruled out.

## Run the example

[Source file](../examples/03.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/03.cpp -o lesson
./lesson
```


```cpp
#include <iostream>

bool prime(unsigned n) {
    if (n < 2) return false;
    for (unsigned d = 2; d <= n / d; ++d) {
        if (n % d == 0) return false;
    }
    return true;
}

int main() {
    for (const unsigned value : {9u, 11u}) {
        std::cout << value << ": " << (prime(value) ? "prime" : "composite") << '\n';
    }
}
```


### Expected output

```text
9: composite
11: prime
```


## Trace the result

For 9, 2 leaves a remainder and 3 divides it exactly. For 11, both fail and no larger candidate can be its smallest factor.

## A mistake to debug

Put the bounds check before indexing. In `index < values.size() && values[index] != key`, short-circuiting protects the second operand.

## Try it

Trace candidate divisors for 2, 25, and 29 and explain the stopping point.

[Practice problem P03](../practice/questions.md#p03)
