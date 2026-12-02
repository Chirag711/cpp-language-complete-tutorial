# 19 · Binary data, byte order, and representation


Decode portable binary values instead of depending on machine layout.

## How it works

A protocol or file format specifies byte order and width independently of the machine. Work with bytes, widen them to a suitable unsigned type, and reconstruct the number using shifts or multiply-add. This makes the bounds of each access and the order of significance explicit.

Object representation may contain padding and its byte order depends on the target. Mapping an arbitrary buffer to a wider pointer can violate alignment or type-access rules. `std::memcpy` and `std::bit_cast` have appropriate representation-copying uses; explicit decoding remains clear when external bytes have a required format.

## Run the example

[Source file](../examples/19.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/19.cpp -o lesson
./lesson
```


```cpp
#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>

std::uint32_t from_big_endian(const std::array<std::byte, 4>& bytes) {
    std::uint32_t value{};
    for (const auto byte : bytes) {
        value = (value << 8) | std::to_integer<std::uint32_t>(byte);
    }
    return value;
}

int main() {
    const std::array bytes{std::byte{0}, std::byte{1}, std::byte{2}, std::byte{3}};
    std::cout << from_big_endian(bytes) << '\n';
}
```


### Expected output

```text
66051
```


## Trace the result

The bytes 00, 01, 02, 03 become `0x00010203`, or 66051. Each step shifts the previously accumulated value eight bits and incorporates one new octet.

## A mistake to debug

Shifting an 8-bit value first relies on integer promotion and can use the wrong signed width. Widen before shifting and use an unsigned result type.

## Try it

Add a matching encoder and verify round trips for zero and the maximum 32-bit value.

[Practice problem P09](../practice/questions.md#p09)
