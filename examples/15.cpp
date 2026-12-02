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
