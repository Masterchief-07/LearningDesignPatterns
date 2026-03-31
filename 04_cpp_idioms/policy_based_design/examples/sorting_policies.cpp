// Policy-Based Design — Sorting policies example
// A Sorter whose comparison strategy is injected at compile time.

#include <algorithm>
#include <concepts>
#include <format>
#include <iostream>
#include <string_view>
#include <vector>

// ── Concept constraining a compare policy ───────────────────────────────────

template <typename P, typename T>
concept ComparePolicyConcept = requires(P p, const T& a, const T& b) {
    { p.compare(a, b) } -> std::convertible_to<bool>;
};

// ── Compare policies ────────────────────────────────────────────────────────

struct Ascending {
    template <typename T>
    bool compare(const T& a, const T& b) const { return a < b; }
};

struct Descending {
    template <typename T>
    bool compare(const T& a, const T& b) const { return a > b; }
};

// ── Sorter host class ───────────────────────────────────────────────────────

template <typename ComparePolicy>
class Sorter {
public:
    template <typename T>
        requires ComparePolicyConcept<ComparePolicy, T>
    void sort(std::vector<T>& data) const {
        std::sort(data.begin(), data.end(),
                  [this](const T& a, const T& b) {
                      return policy_.compare(a, b);
                  });
    }

private:
    ComparePolicy policy_;
};

// ── Helpers ─────────────────────────────────────────────────────────────────

void print(std::string_view label, const std::vector<int>& v) {
    std::cout << std::format("{:<14}", label);
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << std::format("{}", v[i]);
    }
    std::cout << '\n';
}

// ── Client code ─────────────────────────────────────────────────────────────

int main() {
    std::vector<int> data = {42, 7, 19, 3, 88, 15, 61};
    print("Original:", data);

    auto ascending = data;
    Sorter<Ascending>{}.sort(ascending);
    print("Ascending:", ascending);

    auto descending = data;
    Sorter<Descending>{}.sort(descending);
    print("Descending:", descending);
}
