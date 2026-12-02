# 18 · Runtime polymorphism and type-safe variants


Choose between a virtual interface and an explicit set of alternatives.

## How it works

A virtual method dispatches using the object's dynamic type when called through a base reference or pointer. A polymorphic base that supports deletion through a base pointer needs a virtual destructor. Passing a derived object by base value can slice off its derived state.

`std::variant` stores one of a compile-time list of alternatives. `std::visit` requires the visitor to handle each possible alternative. A variant works well for a closed set of values. A virtual interface is useful when callers can add implementations without editing the original alternatives.

## Run the example

[Source file](../examples/18.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/18.cpp -o lesson
./lesson
```


```cpp
#include <iostream>
#include <string>
#include <type_traits>
#include <variant>

struct Quantity { int value; };
struct Label { std::string text; };

int main() {
    const std::variant<Quantity, Label> field{Quantity{7}};
    std::visit([](const auto& value) {
        using Type = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<Type, Quantity>) {
            std::cout << "quantity=" << value.value << '\n';
        } else {
            std::cout << "label=" << value.text << '\n';
        }
    }, field);
}
```


### Expected output

```text
quantity=7
```


## Trace the result

The variant holds `Quantity{7}`, so visitation binds the overload selected for `Quantity` and prints `quantity=7`. Changing it to the label alternative selects the other branch.

## A mistake to debug

An unchecked `std::get<T>` throws when the variant holds another type. Use `std::get_if`, `std::holds_alternative`, or a complete visitor when the active type varies.

## Try it

Add a third alternative and observe how a visitor without its handling fails to compile.

[Practice problem P19](../practice/questions.md#p19)
