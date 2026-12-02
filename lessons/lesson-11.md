# 11 · Templates, concepts, and compile-time checks


Express type requirements and separate compile-time selection from runtime execution.

## How it works

A function template describes a family of functions. Its parameters can be inferred from arguments. A C++20 concept constrains template use and improves diagnostics by making requirements visible. `if constexpr` discards the unused branch after template substitution.

A `constexpr` function can execute at compile time when given suitable arguments in a context that requires a constant. It can also execute at runtime. Use `static_assert` for required compile-time properties.

## Run the example

[Source file](../examples/11.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/11.cpp -o lesson
./lesson
```


```cpp
#include <concepts>
#include <iostream>

template<std::integral T>
constexpr T twice(T value) { return static_cast<T>(value + value); }

static_assert(twice(4) == 8);

int main() {
    std::cout << twice(4) << '\n';
}
```


### Expected output

```text
8
```


## Trace the result

The custom concept accepts integral types after the expression parameter is deduced. `twice(4)` satisfies the compile-time check and returns 8.

## A mistake to debug

A concept that checks the presence of `+` cannot by itself prove an addition fits in the numeric range. Keep the runtime preconditions explicit.

## Try it

Constrain a template to signed integral types, and test the rejection of `double` in a temporary file.

[Practice problem P12](../practice/questions.md#p12)
