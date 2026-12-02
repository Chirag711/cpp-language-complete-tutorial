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
