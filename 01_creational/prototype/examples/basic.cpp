#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

// --- Prototype interface ---

class Shape {
public:
    virtual ~Shape() = default;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual std::string describe() const = 0;

    void setPosition(double x, double y) { x_ = x; y_ = y; }
    double x() const { return x_; }
    double y() const { return y_; }

protected:
    double x_ = 0.0;
    double y_ = 0.0;
};

// --- Concrete prototypes ---

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}

    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Circle>(*this);
    }

    std::string describe() const override {
        return std::format("Circle(r={}, pos=[{}, {}])", radius_, x_, y_);
    }

    void setRadius(double r) { radius_ = r; }

private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width_(w), height_(h) {}

    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Rectangle>(*this);
    }

    std::string describe() const override {
        return std::format("Rectangle({}x{}, pos=[{}, {}])",
                           width_, height_, x_, y_);
    }

    void setSize(double w, double h) { width_ = w; height_ = h; }

private:
    double width_;
    double height_;
};

// --- Prototype registry ---

class PrototypeRegistry {
public:
    void addPrototype(const std::string& key, std::unique_ptr<Shape> proto) {
        prototypes_[key] = std::move(proto);
    }

    std::unique_ptr<Shape> create(const std::string& key) const {
        auto it = prototypes_.find(key);
        if (it == prototypes_.end()) return nullptr;
        return it->second->clone();
    }

private:
    std::unordered_map<std::string, std::unique_ptr<Shape>> prototypes_;
};

// --- Client code ---

int main() {
    PrototypeRegistry registry;

    registry.addPrototype("small-circle", std::make_unique<Circle>(5.0));
    registry.addPrototype("big-rect", std::make_unique<Rectangle>(100.0, 50.0));

    auto c1 = registry.create("small-circle");
    c1->setPosition(10, 20);
    std::cout << std::format("c1: {}\n", c1->describe());

    auto c2 = registry.create("small-circle");
    c2->setPosition(30, 40);
    std::cout << std::format("c2: {}\n", c2->describe());

    auto r1 = registry.create("big-rect");
    r1->setPosition(0, 0);
    std::cout << std::format("r1: {}\n", r1->describe());

    if (auto unknown = registry.create("triangle"); !unknown) {
        std::cout << std::format("Error: '{}' not found in registry\n", "triangle");
    }
}
