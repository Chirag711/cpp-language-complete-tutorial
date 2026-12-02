# 13 · Errors, streams, and exception guarantees


Validate before mutation and choose a useful failure representation.

## How it works

Use `std::optional<T>` when absence is an expected outcome with no further diagnostic needed. Throw an exception when a failure should unwind through several layers. Catch by const reference at a boundary that can recover or report the error.

The basic exception guarantee preserves invariants and ownership. The strong guarantee leaves observable state unchanged on failure. A common approach is to stage changes in a temporary, then commit with a non-throwing operation. File streams close through RAII, but callers should check errors when an explicit close is needed to confirm a write.

## Run the example

[Source file](../examples/13.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/13.cpp -o lesson
./lesson
```


```cpp
#include <iostream>
#include <sstream>

int main() {
    std::istringstream input{"27 nope"};
    int first{};
    if (!(input >> first)) {
        return 1;
    }
    int next{};
    std::cout << first << ' ' << (input >> next ? "valid" : "invalid") << '\n';
}
```


### Expected output

```text
27 invalid
```


## Trace the result

The stream gives the token `27`. A following token is only accepted if formatted numeric extraction succeeds after skipping whitespace.

## A mistake to debug

`while (!stream.eof())` tests a condition left over from a previous read. Use `while (stream >> value)` and inspect the resulting state if partial input is an error.

## Try it

Use `std::getline` to change the grammar from whitespace-delimited values to one value per line.

[Practice problem P09](../practice/questions.md#p09)
