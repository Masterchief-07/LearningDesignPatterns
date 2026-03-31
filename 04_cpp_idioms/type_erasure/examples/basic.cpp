// Type Erasure — basic example
// An "Animal" wrapper that erases the concrete type behind a uniform interface.

#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Animal {
public:
    template <typename T>
    Animal(T obj)
        : impl_{std::make_unique<Model<T>>(std::move(obj))} {}

    Animal(const Animal& other) : impl_{other.impl_->clone()} {}
    Animal& operator=(const Animal& other) {
        impl_ = other.impl_->clone();
        return *this;
    }
    Animal(Animal&&) noexcept = default;
    Animal& operator=(Animal&&) noexcept = default;

    std::string speak() const { return impl_->speak(); }

private:
    struct Concept {
        virtual ~Concept() = default;
        virtual std::string speak() const = 0;
        virtual std::unique_ptr<Concept> clone() const = 0;
    };

    template <typename T>
    struct Model final : Concept {
        T obj_;
        explicit Model(T obj) : obj_{std::move(obj)} {}
        std::string speak() const override { return obj_.speak(); }
        std::unique_ptr<Concept> clone() const override {
            return std::make_unique<Model>(obj_);
        }
    };

    std::unique_ptr<Concept> impl_;
};

// Concrete types — no base class, no virtual methods, completely independent.

struct Dog {
    std::string name;
    std::string speak() const {
        return std::format("{} says: Woof!", name);
    }
};

struct Cat {
    std::string name;
    std::string speak() const {
        return std::format("{} says: Meow!", name);
    }
};

struct Parrot {
    std::string phrase;
    std::string speak() const {
        return std::format("Parrot repeats: \"{}\"", phrase);
    }
};

int main() {
    std::vector<Animal> animals;
    animals.emplace_back(Dog{"Rex"});
    animals.emplace_back(Cat{"Whiskers"});
    animals.emplace_back(Parrot{"Polly wants a cracker"});

    std::cout << "All animals speak:\n";
    for (const auto& a : animals) {
        std::cout << std::format("  {}\n", a.speak());
    }

    std::cout << "\nCopying the vector:\n";
    auto copy = animals;
    for (const auto& a : copy) {
        std::cout << std::format("  {}\n", a.speak());
    }
}
