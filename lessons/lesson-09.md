# 09 · Collections and iterator validity


Choose standard containers using their guarantees and access costs.

## How it works

A vector provides contiguous storage and constant-time random access. A deque supports insertion at either end. An ordered map maintains key order with logarithmic lookup. An unordered map uses hashing and ordinarily has constant-time lookups under a good hash and suitable distribution, with linear worst-case lookup.

Map lookup with `operator[]` creates a default value when a key is missing. Use `find` or `contains` for a query without insertion. When iterating while erasing, use the iterator returned by `erase` if the container documents that operation.

## Run the example

[Source file](../examples/09.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/09.cpp -o lesson
./lesson
```


```cpp
#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> counts;
    for (auto word : {"pear", "apple", "apple"}) ++counts[word];
    for (const auto& [word, count] : counts) {
        std::cout << word << ':' << count << '\n';
    }
}
```


### Expected output

```text
apple:2
pear:1
```


## Trace the result

Each token increments one bucket. Iteration over a `map` orders the fruit names lexicographically, regardless of the order in which they arrived.

## A mistake to debug

Changing the keys used by a hash function or ordering relation while entries are in a container can invalidate the assumptions that allow the container to find them.

## Try it

Replace the map with an unordered map, then explicitly sort its keys for a deterministic report.

[Practice problem P07](../practice/questions.md#p07)
