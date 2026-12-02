#include <charconv>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>

using Quantity = std::int64_t;

bool uppercase(char character) {
    return character >= 'A' && character <= 'Z';
}

bool valid_sku(std::string_view sku) {
    if (sku.empty() || sku.size() > 16 || !uppercase(sku.front())) return false;
    for (const char character : sku) {
        if (!uppercase(character) && (character < '0' || character > '9')) return false;
    }
    return true;
}

Quantity parse_delta(std::string_view token) {
    Quantity value{};
    const auto end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, value);
    if (parsed.ec != std::errc{} || parsed.ptr != end || value < -1000000 || value > 1000000) {
        throw std::runtime_error("invalid adjustment");
    }
    return value;
}

void apply_record(std::map<std::string, Quantity>& stock, std::string_view record) {
    const auto tab = record.find('\t');
    if (tab == std::string_view::npos) throw std::runtime_error("expected SKU and adjustment");
    const auto sku = record.substr(0, tab);
    if (!valid_sku(sku)) throw std::runtime_error("invalid SKU");
    const Quantity delta = parse_delta(record.substr(tab + 1));
    const auto key = std::string{sku};
    const auto position = stock.find(key);
    const Quantity current = position == stock.end() ? 0 : position->second;
    if (delta < 0 && current < -delta) throw std::runtime_error("quantity would be negative");
    if (delta > 0 && current > std::numeric_limits<Quantity>::max() - delta) {
        throw std::runtime_error("quantity overflow");
    }
    stock.insert_or_assign(key, current + delta);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: inventory PATH\n";
        return 1;
    }
    std::ifstream input{argv[1], std::ios::binary};
    if (!input) {
        std::cerr << "cannot open inventory file\n";
        return 1;
    }
    std::map<std::string, Quantity> stock;
    std::string line;
    std::size_t line_number = 0;
    try {
        while (std::getline(input, line)) {
            ++line_number;
            if (!line.empty() && line.back() == '\r') line.pop_back();
            apply_record(stock, line);
        }
        if (input.bad() || !input.eof()) {
            std::cerr << "cannot read inventory file\n";
            return 1;
        }
    } catch (const std::runtime_error& error) {
        std::cerr << "line " << line_number << ": " << error.what() << '\n';
        return 1;
    }
    for (const auto& [sku, quantity] : stock) {
        std::cout << sku << '\t' << quantity << '\n';
    }
    std::cout.flush();
    return std::cout ? 0 : 1;
}
