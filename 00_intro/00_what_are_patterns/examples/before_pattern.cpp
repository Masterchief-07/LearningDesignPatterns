#include <cmath>
#include <format>
#include <iostream>
#include <numbers>
#include <string>

void print_area(const std::string& shape, double p1, double p2 = 0.0)
{
    double area = 0.0;

    if (shape == "circle") {
        area = std::numbers::pi * p1 * p1;
    } else if (shape == "rectangle") {
        area = p1 * p2;
    } else if (shape == "triangle") {
        area = 0.5 * p1 * p2;
    } else {
        std::cout << std::format("Unknown shape: {}\n", shape);
        return;
    }

    std::cout << std::format("Shape: {:>10}  |  Area: {:.2f}\n", shape, area);
}

int main()
{
    // Every new shape means another else-if branch here AND in every
    // function that cares about shapes.  This doesn't scale.
    print_area("circle",    5.0);
    print_area("rectangle", 4.0, 6.0);
    print_area("triangle",  3.0, 7.0);
    print_area("hexagon",   4.0);        // unsupported — silent failure path
}
