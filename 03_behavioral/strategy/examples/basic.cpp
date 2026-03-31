#include <algorithm>
#include <format>
#include <iostream>
#include <memory>
#include <vector>

// ---------- Strategy interface ----------

class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(std::vector<int>& data) = 0;
    virtual std::string name() const = 0;
};

// ---------- Concrete strategies ----------

class BubbleSort : public SortStrategy {
public:
    void sort(std::vector<int>& data) override {
        for (std::size_t i = 0; i < data.size(); ++i)
            for (std::size_t j = 1; j < data.size() - i; ++j)
                if (data[j - 1] > data[j])
                    std::swap(data[j - 1], data[j]);
    }
    std::string name() const override { return "BubbleSort"; }
};

class QuickSort : public SortStrategy {
public:
    void sort(std::vector<int>& data) override {
        qsort(data, 0, static_cast<int>(data.size()) - 1);
    }
    std::string name() const override { return "QuickSort"; }

private:
    void qsort(std::vector<int>& v, int lo, int hi) {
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

// ---------- Context ----------

class Sorter {
public:
    explicit Sorter(std::unique_ptr<SortStrategy> strategy)
        : strategy_{std::move(strategy)} {}

    void setStrategy(std::unique_ptr<SortStrategy> s) { strategy_ = std::move(s); }

    void sort(std::vector<int>& data) {
        std::cout << std::format("Sorting with {}...\n", strategy_->name());
        strategy_->sort(data);
    }

private:
    std::unique_ptr<SortStrategy> strategy_;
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

    print("Before", data1);

    Sorter sorter{std::make_unique<BubbleSort>()};
    sorter.sort(data1);
    print("After ", data1);

    std::cout << '\n';

    print("Before", data2);
    sorter.setStrategy(std::make_unique<QuickSort>());
    sorter.sort(data2);
    print("After ", data2);
}
