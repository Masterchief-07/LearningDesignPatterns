// Type Erasure — std::function as a standard example
// std::function erases the concrete callable type behind a uniform interface.

#include <format>
#include <functional>
#include <iostream>
#include <vector>

int add(int a, int b) { return a + b; }

struct Multiplier {
    int factor;
    int operator()(int a, int b) const { return a * b * factor; }
};

int main() {
    std::vector<std::function<int(int, int)>> ops;

    ops.push_back(add);                                  // function pointer
    ops.push_back([](int a, int b) { return a - b; });   // lambda
    ops.push_back(Multiplier{3});                         // functor

    const char* labels[] = {"add", "subtract", "multiply×3"};

    int a = 10, b = 4;
    std::cout << std::format("a = {}, b = {}\n\n", a, b);

    for (std::size_t i = 0; i < ops.size(); ++i) {
        int result = ops[i](a, b);
        std::cout << std::format("  {:>12}({}, {}) = {}\n", labels[i], a, b, result);
    }
}
