#include <format>
#include <iostream>
#include <memory>
#include <string>

// Component interface.
class Beverage {
public:
    virtual ~Beverage() = default;
    [[nodiscard]] virtual double      cost()        const = 0;
    [[nodiscard]] virtual std::string description() const = 0;
};

// ConcreteComponent.
class Espresso : public Beverage {
public:
    double      cost()        const override { return 1.99; }
    std::string description() const override { return "Espresso"; }
};

class HouseBlend : public Beverage {
public:
    double      cost()        const override { return 0.89; }
    std::string description() const override { return "House Blend"; }
};

// Base Decorator.
class BeverageDecorator : public Beverage {
public:
    explicit BeverageDecorator(std::unique_ptr<Beverage> wrapped)
        : wrapped_{std::move(wrapped)} {}

protected:
    std::unique_ptr<Beverage> wrapped_;
};

// ConcreteDecorators.
class MilkDecorator : public BeverageDecorator {
public:
    using BeverageDecorator::BeverageDecorator;
    double cost()        const override { return wrapped_->cost() + 0.30; }
    std::string description() const override {
        return wrapped_->description() + " + Milk";
    }
};

class SugarDecorator : public BeverageDecorator {
public:
    using BeverageDecorator::BeverageDecorator;
    double cost()        const override { return wrapped_->cost() + 0.20; }
    std::string description() const override {
        return wrapped_->description() + " + Sugar";
    }
};

class WhipDecorator : public BeverageDecorator {
public:
    using BeverageDecorator::BeverageDecorator;
    double cost()        const override { return wrapped_->cost() + 0.50; }
    std::string description() const override {
        return wrapped_->description() + " + Whip";
    }
};

void printOrder(const Beverage& b) {
    std::cout << std::format("  {:<35} ${:.2f}\n", b.description(), b.cost());
}

int main() {
    std::cout << "=== Coffee Shop Orders ===\n\n";

    // Plain espresso.
    auto order1 = std::make_unique<Espresso>();
    printOrder(*order1);

    // Espresso + Milk + Sugar.
    std::unique_ptr<Beverage> order2 = std::make_unique<Espresso>();
    order2 = std::make_unique<MilkDecorator>(std::move(order2));
    order2 = std::make_unique<SugarDecorator>(std::move(order2));
    printOrder(*order2);

    // House Blend + Milk + Milk + Whip (double milk!).
    std::unique_ptr<Beverage> order3 = std::make_unique<HouseBlend>();
    order3 = std::make_unique<MilkDecorator>(std::move(order3));
    order3 = std::make_unique<MilkDecorator>(std::move(order3));
    order3 = std::make_unique<WhipDecorator>(std::move(order3));
    printOrder(*order3);

    // Espresso + everything.
    std::unique_ptr<Beverage> order4 = std::make_unique<Espresso>();
    order4 = std::make_unique<MilkDecorator>(std::move(order4));
    order4 = std::make_unique<SugarDecorator>(std::move(order4));
    order4 = std::make_unique<WhipDecorator>(std::move(order4));
    std::cout << std::format("\n  Fully loaded: {}\n  Total: ${:.2f}\n",
                             order4->description(), order4->cost());
}
