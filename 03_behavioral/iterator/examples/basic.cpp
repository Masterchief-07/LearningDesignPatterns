#include <algorithm>
#include <format>
#include <iostream>
#include <ranges>
#include <vector>

class NumberRange {
public:
    NumberRange(int start, int end) : start_{start}, end_{end} {}

    class Iterator {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type      = int;

        Iterator() = default;
        explicit Iterator(int value) : value_{value} {}

        int  operator*()  const { return value_; }
        Iterator& operator++()    { ++value_; return *this; }
        Iterator  operator++(int) { auto tmp = *this; ++value_; return tmp; }

        bool operator==(const Iterator& other) const { return value_ == other.value_; }
        bool operator!=(const Iterator& other) const { return value_ != other.value_; }

    private:
        int value_{};
    };

    Iterator begin() const { return Iterator{start_}; }
    Iterator end()   const { return Iterator{end_};   }

private:
    int start_;
    int end_;
};

int main() {
    NumberRange range{1, 11};

    std::cout << "All numbers in [1, 11):\n  ";
    for (int n : range) {
        std::cout << std::format("{} ", n);
    }
    std::cout << "\n\n";

    std::cout << "Even numbers (via ranges::views::filter):\n  ";
    for (int n : range | std::views::filter([](int x) { return x % 2 == 0; })) {
        std::cout << std::format("{} ", n);
    }
    std::cout << "\n\n";

    std::cout << "Squared odds (filter + transform):\n  ";
    auto squared_odds = range
        | std::views::filter([](int x) { return x % 2 != 0; })
        | std::views::transform([](int x) { return x * x; });

    for (int n : squared_odds) {
        std::cout << std::format("{} ", n);
    }
    std::cout << "\n\n";

    auto materialized = squared_odds
        | std::ranges::to<std::vector>();
    std::cout << std::format("Materialized vector size: {}\n", materialized.size());
}
