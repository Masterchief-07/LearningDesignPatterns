#include <format>
#include <iostream>
#include <string>
#include <variant>

// ---------- States as plain structs ----------

struct Red    { static constexpr auto label = "Red";    static constexpr int seconds = 30; };
struct Yellow { static constexpr auto label = "Yellow"; static constexpr int seconds = 5;  };
struct Green  { static constexpr auto label = "Green";  static constexpr int seconds = 25; };

using TrafficLight = std::variant<Red, Yellow, Green>;

// ---------- Transition logic via std::visit ----------

TrafficLight next(const TrafficLight& current) {
    return std::visit([](auto&& s) -> TrafficLight {
        using S = std::decay_t<decltype(s)>;
        if constexpr (std::is_same_v<S, Red>)    return Green{};
        if constexpr (std::is_same_v<S, Green>)  return Yellow{};
        if constexpr (std::is_same_v<S, Yellow>) return Red{};
    }, current);
}

std::string describe(const TrafficLight& light) {
    return std::visit([](auto&& s) -> std::string {
        return std::format("{} ({}s)", s.label, s.seconds);
    }, light);
}

// ---------- Demo ----------

int main() {
    TrafficLight light = Red{};

    constexpr int cycles = 9;
    for (int i = 0; i < cycles; ++i) {
        std::cout << std::format("Step {:>2}: {}\n", i, describe(light));
        light = next(light);
    }
}
