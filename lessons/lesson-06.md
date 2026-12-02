# 06 · Strings, string views, and full parsing


Parse a numeric token without copying it or silently accepting junk.

## How it works

`std::string` owns characters. `std::string_view` borrows a pointer and length and can refer to part of a larger string. A view is not guaranteed to be null-terminated, so use interfaces that take lengths or iterator pairs.

`std::from_chars` parses numbers from `[first,last)` and reports an error code and an end pointer. Verify both. For signed integer parsing it accepts a minus sign, does not skip whitespace, and does not accept a leading plus. Declare your grammar before choosing a parser.

## Run the example

[Source file](../examples/06.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/06.cpp -o lesson
./lesson
```


```cpp
#include <charconv>
#include <iostream>
#include <optional>
#include <string_view>

std::optional<int> parse(std::string_view text) {
    if (text.empty()) return std::nullopt;
    int number{};
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, number);
    if (result.ec != std::errc{} || result.ptr != end) return std::nullopt;
    return number;
}

int main() {
    std::cout << parse("42").value() << '\n';
    std::cout << (parse("42x") ? "valid" : "invalid") << '\n';
}
```


### Expected output

```text
42
invalid
```


## Trace the result

For `42`, the pointer reaches the end. For `42x`, the numeric prefix can succeed, but the pointer still points at `x`, so the wrapper rejects it.

## A mistake to debug

`std::string_view view = make_string()` can leave a view into a temporary destroyed at the end of the statement. Keep an owned string wherever the characters need to outlive the expression.

## Try it

Add an explicit test for an empty token, a leading plus, and integer overflow.

[Practice problem P09](../practice/questions.md#p09)
