#include <cmath>
#include <expected>
#include <format>
#include <iostream>
#include <memory>
#include <numbers>
#include <string>

// --- Product hierarchy ---

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string describe() const = 0;
};

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}

    double area() const override {
        return std::numbers::pi * radius_ * radius_;
    }
    std::string describe() const override {
        return std::format("Circle(r={})", radius_);
    }

private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width_(w), height_(h) {}

    double area() const override { return width_ * height_; }
    std::string describe() const override {
        return std::format("Rectangle({}x{})", width_, height_);
    }

private:
    double width_;
    double height_;
};

// --- Fallible factory function returning std::expected ---

using ShapeResult = std::expected<std::unique_ptr<Shape>, std::string>;

ShapeResult createShape(std::string_view type, double a, double b = 0.0) {
    if (type == "circle") {
        if (a <= 0) return std::unexpected("Circle radius must be positive");
        return std::make_unique<Circle>(a);
    }
    if (type == "rectangle") {
        if (a <= 0 || b <= 0) return std::unexpected("Rectangle dimensions must be positive");
        return std::make_unique<Rectangle>(a, b);
    }
    return std::unexpected(std::format("Unknown shape type: '{}'", type));
}

// --- Client code ---

void tryCreate(std::string_view type, double a, double b = 0.0) {
    auto result = createShape(type, a, b);

    if (result) {
        auto& shape = *result;
        std::cout << std::format("{} — area = {:.2f}\n",
                                 shape->describe(), shape->area());
    } else {
        std::cout << std::format("Error: {}\n", result.error());
    }
}

int main() {
    tryCreate("circle", 5.0);
    tryCreate("rectangle", 4.0, 3.0);
    tryCreate("triangle", 1.0);
    tryCreate("circle", -2.0);
}
