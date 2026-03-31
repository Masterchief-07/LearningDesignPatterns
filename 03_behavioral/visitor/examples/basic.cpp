#include <cmath>
#include <format>
#include <iostream>
#include <memory>
#include <numbers>
#include <vector>

// ---------- Forward declarations ----------

class Circle;
class Rectangle;

// ---------- Visitor interface ----------

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Circle& c)    = 0;
    virtual void visit(Rectangle& r) = 0;
};

// ---------- Element interface ----------

class Shape {
public:
    virtual ~Shape() = default;
    virtual void accept(Visitor& v) = 0;
};

// ---------- Concrete elements ----------

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_{radius} {}
    double radius() const { return radius_; }
    void accept(Visitor& v) override { v.visit(*this); }
private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width_{w}, height_{h} {}
    double width()  const { return width_; }
    double height() const { return height_; }
    void accept(Visitor& v) override { v.visit(*this); }
private:
    double width_;
    double height_;
};

// ---------- Concrete visitors ----------

class AreaVisitor : public Visitor {
public:
    void visit(Circle& c) override {
        double area = std::numbers::pi * c.radius() * c.radius();
        std::cout << std::format("  Circle(r={})      area = {:.2f}\n", c.radius(), area);
    }
    void visit(Rectangle& r) override {
        double area = r.width() * r.height();
        std::cout << std::format("  Rect({}x{})       area = {:.2f}\n",
                                 r.width(), r.height(), area);
    }
};

class PerimeterVisitor : public Visitor {
public:
    void visit(Circle& c) override {
        double p = 2.0 * std::numbers::pi * c.radius();
        std::cout << std::format("  Circle(r={})      perimeter = {:.2f}\n", c.radius(), p);
    }
    void visit(Rectangle& r) override {
        double p = 2.0 * (r.width() + r.height());
        std::cout << std::format("  Rect({}x{})       perimeter = {:.2f}\n",
                                 r.width(), r.height(), p);
    }
};

// ---------- Demo ----------

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(5.0));
    shapes.push_back(std::make_unique<Rectangle>(4.0, 6.0));
    shapes.push_back(std::make_unique<Circle>(1.5));

    AreaVisitor area;
    PerimeterVisitor perimeter;

    std::cout << "Areas:\n";
    for (auto& s : shapes) s->accept(area);

    std::cout << "\nPerimeters:\n";
    for (auto& s : shapes) s->accept(perimeter);
}
