#include <format>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

// --- Product ---

struct Pizza {
    std::string size;
    std::string crust;
    std::vector<std::string> toppings;
    std::optional<std::string> special_instructions;

    void describe() const {
        std::cout << std::format("Pizza: {} on {} crust\n", size, crust);
        std::cout << "  Toppings:";
        for (const auto& t : toppings)
            std::cout << std::format(" [{}]", t);
        std::cout << "\n";

        if (special_instructions)
            std::cout << std::format("  Note: {}\n", *special_instructions);
    }
};

// --- Fluent Builder ---

class PizzaBuilder {
public:
    PizzaBuilder& setSize(std::string_view s) {
        pizza_.size = s;
        return *this;
    }

    PizzaBuilder& setCrust(std::string_view c) {
        pizza_.crust = c;
        return *this;
    }

    PizzaBuilder& addTopping(std::string_view t) {
        pizza_.toppings.emplace_back(t);
        return *this;
    }

    PizzaBuilder& setSpecialInstructions(std::string_view note) {
        pizza_.special_instructions = std::string(note);
        return *this;
    }

    Pizza build() {
        Pizza result = std::move(pizza_);
        pizza_ = {};
        return result;
    }

private:
    Pizza pizza_;
};

// --- Client code ---

int main() {
    PizzaBuilder builder;

    Pizza margherita = builder
        .setSize("Medium")
        .setCrust("Thin")
        .addTopping("Mozzarella")
        .addTopping("Tomato sauce")
        .addTopping("Fresh basil")
        .build();

    Pizza meatLovers = builder
        .setSize("Large")
        .setCrust("Stuffed")
        .addTopping("Pepperoni")
        .addTopping("Sausage")
        .addTopping("Bacon")
        .addTopping("Ham")
        .setSpecialInstructions("Extra crispy, please!")
        .build();

    std::cout << "=== Order 1 ===\n";
    margherita.describe();

    std::cout << "\n=== Order 2 ===\n";
    meatLovers.describe();
}
