#include <format>
#include <iostream>
#include <string>
#include <string_view>

// --- Meyers' Singleton Logger ---

class Logger {
public:
    static Logger& instance() {
        static Logger logger;
        return logger;
    }

    void log(std::string_view message) {
        ++count_;
        std::cout << std::format("[LOG #{}] {}\n", count_, message);
    }

    int messageCount() const { return count_; }

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger() { std::cout << "Logger created (once)\n"; }
    int count_ = 0;
};

// --- Simulated modules that share the logger ---

namespace auth {
void login(std::string_view user) {
    Logger::instance().log(std::format("auth: user '{}' logged in", user));
}

void logout(std::string_view user) {
    Logger::instance().log(std::format("auth: user '{}' logged out", user));
}
} // namespace auth

namespace orders {
void placeOrder(int id) {
    Logger::instance().log(std::format("orders: order #{} placed", id));
}
} // namespace orders

// --- Client code ---

int main() {
    auth::login("alice");
    orders::placeOrder(1001);
    auth::logout("alice");

    std::cout << std::format("\nTotal messages logged: {}\n",
                             Logger::instance().messageCount());
}
