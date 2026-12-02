# 04 · Functions, references, and recursion


Write precise contracts and choose between value, reference, and const-reference parameters.

## How it works

Pass a small independent number by value. Use a reference when a function updates an existing object, and a const reference when it observes an expensive-to-copy object. Return a result by value when ownership of a new result should go to the caller.

A recursive algorithm needs a base case and a decreasing measure. Euclid's algorithm preserves the common divisors when replacing `(a,b)` with `(b,a%b)`. Each nonzero remainder is smaller than the previous second operand. Iteration avoids stacking recursive calls.

## Run the example

[Source file](../examples/04.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/04.cpp -o lesson
./lesson
```


```cpp
#include <iostream>

unsigned gcd(unsigned a, unsigned b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int main() {
    std::cout << gcd(48, 18) << '\n';
}
```


### Expected output

```text
6
```


## Trace the result

For 48 and 18, the states are `(18,12)`, `(12,6)`, and `(6,0)`. The last nonzero value is 6.

## A mistake to debug

Returning a reference to a local object leaves the caller with a dangling reference. Return a value or return a reference to an object whose lifetime is guaranteed by the contract.

## Try it

Implement the iterative GCD, then define the intended result of `(0,0)`.

[Practice problem P04](../practice/questions.md#p04)
