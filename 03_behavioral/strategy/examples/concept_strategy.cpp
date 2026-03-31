#include <algorithm>
#include <concepts>
#include <format>
#include <iostream>
#include <vector>

// ---------- Concept ----------

template <typename T>
concept Sortable = requires(T t, std::vector<int>& v) {
    { t.sort(v) };
    { t.name() } -> std::convertible_to<std::string>;
};

// ---------- Concrete strategies (plain structs) ----------

struct BubbleSort {
    void sort(std::vector<int>& data) const {
        for (std::size_t i = 0; i < data.size(); ++i)
            for (std::size_t j = 1; j < data.size() - i; ++j)
                if (data[j - 1] > data[j])
                    std::swap(data[j - 1], data[j]);
    }
    std::string name() const { return "BubbleSort"; }
};

struct QuickSort {
    void sort(std::vector<int>& data) const {
        qsort(data, 0, static_cast<int>(data.size()) - 1);
    }
    std::string name() const { return "QuickSort"; }

private:
    void qsort(std::vector<int>& v, int lo, int hi) const {
        if (lo >= hi) return;
        int pivot = v[static_cast<std::size_t>(hi)];
        int i = lo;
        for (int j = lo; j < hi; ++j)
            if (v[static_cast<std::size_t>(j)] < pivot)
                std::swap(v[static_cast<std::size_t>(i++)],
                          v[static_cast<std::size_t>(j)]);
        std::swap(v[static_cast<std::size_t>(i)],
                  v[static_cast<std::size_t>(hi)]);
        qsort(v, lo, i - 1);
        qsort(v, i + 1, hi);
    }
};

// ---------- Context (compile-time strategy) ----------

template <Sortable S>
class Sorter {
public:
    explicit Sorter(S strategy = {}) : strategy_{std::move(strategy)} {}

    void sort(std::vector<int>& data) {
        std::cout << std::format("Sorting with {}...\n", strategy_.name());
        strategy_.sort(data);
    }

private:
    S strategy_;
};

// ---------- Helpers ----------

void print(const std::string& label, const std::vector<int>& v) {
    std::cout << std::format("{}: [", label);
    for (std::size_t i = 0; i < v.size(); ++i)
        std::cout << std::format("{}{}", v[i], (i + 1 < v.size() ? ", " : ""));
    std::cout << "]\n";
}

// ---------- Demo ----------

int main() {
    std::vector<int> data1 = {42, 15, 8, 23, 4, 16};
    std::vector<int> data2 = data1;

    Sorter<BubbleSort> bubble;
    print("Before", data1);
    bubble.sort(data1);
    print("After ", data1);

    std::cout << '\n';

    Sorter<QuickSort> quick;
    print("Before", data2);
    quick.sort(data2);
    print("After ", data2);

    // Uncomment to see the concept constraint fail at compile time:
    // struct Bad { void foo() {} };
    // Sorter<Bad> bad;  // error: Bad does not satisfy Sortable
}
