#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <numbers>
#include <numeric>
#include <span>
#include <vector>

// --- Abstraction (DIP: high-level code depends on this, not on concretions) ---

struct Shape {
    virtual ~Shape() = default;
    virtual double area() const = 0;
};

// --- Concrete shapes (OCP: add new shapes without touching existing code) ---

struct Circle : Shape {
    double radius;
    explicit Circle(double r) : radius{r} {}
    double area() const override { return std::numbers::pi * radius * radius; }
};

struct Rectangle : Shape {
    double w, h;
    Rectangle(double w, double h) : w{w}, h{h} {}
    double area() const override { return w * h; }
};

struct Triangle : Shape {
    double base, height;
    Triangle(double b, double h) : base{b}, height{h} {}
    double area() const override { return 0.5 * base * height; }
};

// DIP: this function depends only on the Shape abstraction.
// OCP: it never needs modification when new shapes are added.
double total_area(std::span<const std::unique_ptr<Shape>> shapes)
{
    double sum = 0.0;
    for (const auto& s : shapes)
        sum += s->area();
    return sum;
}

int main()
{
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(5.0));
    shapes.push_back(std::make_unique<Rectangle>(4.0, 6.0));
    shapes.push_back(std::make_unique<Triangle>(3.0, 7.0));

    for (const auto& s : shapes) {
        std::cout << std::format("  area = {:.2f}\n", s->area());
    }

    std::cout << std::format("\nTotal area = {:.2f}\n", total_area(shapes));
}
