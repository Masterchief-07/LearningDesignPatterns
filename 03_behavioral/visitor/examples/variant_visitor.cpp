#include <cmath>
#include <format>
#include <iostream>
#include <numbers>
#include <variant>
#include <vector>

// ---------- Element types as plain structs ----------

struct Circle    { double radius; };
struct Rectangle { double width, height; };
struct Triangle  { double a, b, c; };

using Shape = std::variant<Circle, Rectangle, Triangle>;

// ---------- Overloaded helper (deduction guide) ----------

template <class... Ts>
struct Overloaded : Ts... { using Ts::operator()...; };

// ---------- Demo ----------

int main() {
    std::vector<Shape> shapes = {
        Circle{5.0},
        Rectangle{4.0, 6.0},
        Triangle{3.0, 4.0, 5.0},
        Circle{1.5},
    };

    auto computeArea = Overloaded{
        [](const Circle& c) -> double {
            return std::numbers::pi * c.radius * c.radius;
        },
        [](const Rectangle& r) -> double {
            return r.width * r.height;
        },
        [](const Triangle& t) -> double {
            double s = (t.a + t.b + t.c) / 2.0;
            return std::sqrt(s * (s - t.a) * (s - t.b) * (s - t.c));
        },
    };

    auto describe = Overloaded{
        [](const Circle& c)    { return std::format("Circle(r={})", c.radius); },
        [](const Rectangle& r) { return std::format("Rect({}x{})", r.width, r.height); },
        [](const Triangle& t)  { return std::format("Tri({},{},{})", t.a, t.b, t.c); },
    };

    std::cout << "Areas (variant + std::visit):\n";
    for (const auto& shape : shapes) {
        auto name = std::visit(describe, shape);
        auto area = std::visit(computeArea, shape);
        std::cout << std::format("  {:<20} area = {:.2f}\n", name, area);
    }
}
