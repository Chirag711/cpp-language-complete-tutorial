# 15 · Searching, graphs, and complexity


Use an invariant for binary search and a queue for shortest paths.

## How it works

For lower bound, values below `low` are smaller than the key and values at or above `high` are at least the key. Use `low + (high-low)/2` and stop when the bounds meet. The range must already be sorted under the comparison used for searching.

In an unweighted graph, BFS processes vertices in increasing distance from the start. Mark a vertex when enqueuing it to prevent repeated work. Adjacency lists permit O(V+E) traversal; an adjacency matrix typically requires O(V²) neighbor scanning.

## Run the example

[Source file](../examples/15.cpp)

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread examples/15.cpp -o lesson
./lesson
```


```cpp
#include <array>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    const std::array<std::vector<int>, 4> edges{{{1, 2}, {3}, {3}, {}}};
    std::array distance{0, -1, -1, -1};
    std::queue<int> todo;
    todo.push(0);
    while (!todo.empty()) {
        int node = todo.front();
        todo.pop();
        for (int next : edges[node]) {
            if (distance[next] == -1) {
                distance[next] = distance[node] + 1;
                todo.push(next);
            }
        }
    }
    std::cout << distance[0] << ' ' << distance[1] << ' ' << distance[2]
              << ' ' << distance[3] << '\n';
}
```


### Expected output

```text
0 1 1 2
```


## Trace the result

Vertex 0 enqueues 1 and 2 at distance one. Vertex 1 then adds 3 at distance two. Vertex 2 observes that 3 already has a distance.

## A mistake to debug

Marking only when removing a vertex can enqueue the same vertex repeatedly. Check scale, disconnected graphs, cycles, and the case where source equals target.

## Try it

Return the actual shortest path by recording a predecessor at discovery.

[Practice problem P15](../practice/questions.md#p15)
