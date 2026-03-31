#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

struct Shape {
    virtual ~Shape() = default;
    virtual std::string name() const = 0;
    virtual double      area() const = 0;
};

struct Circle : Shape {
    double radius;
    explicit Circle(double r) : radius{r} {}
    std::string name() const override { return "circle"; }
    double      area() const override { return std::numbers::pi * radius * radius; }
};

struct Rectangle : Shape {
    double w, h;
    Rectangle(double w, double h) : w{w}, h{h} {}
    std::string name() const override { return "rectangle"; }
    double      area() const override { return w * h; }
};

struct Triangle : Shape {
    double base, height;
    Triangle(double b, double h) : base{b}, height{h} {}
    std::string name() const override { return "triangle"; }
    double      area() const override { return 0.5 * base * height; }
};

// A tiny factory — adding a new shape requires only a new class,
// not editing every function that works with shapes.
std::unique_ptr<Shape> make_shape(const std::string& kind, double p1, double p2 = 0.0)
{
    if (kind == "circle")    return std::make_unique<Circle>(p1);
    if (kind == "rectangle") return std::make_unique<Rectangle>(p1, p2);
    if (kind == "triangle")  return std::make_unique<Triangle>(p1, p2);
    return nullptr;
}

int main()
{
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(make_shape("circle",    5.0));
    shapes.push_back(make_shape("rectangle", 4.0, 6.0));
    shapes.push_back(make_shape("triangle",  3.0, 7.0));

    for (const auto& s : shapes) {
        if (s) {
            std::cout << std::format("Shape: {:>10}  |  Area: {:.2f}\n",
                                     s->name(), s->area());
        }
    }
}
