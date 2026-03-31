#include <format>
#include <iostream>
#include <string>
#include <string_view>

// --- Logger (NOT a singleton — just a regular class) ---

class Logger {
public:
    void log(std::string_view message) {
        ++count_;
        std::cout << std::format("[LOG #{}] {}\n", count_, message);
    }

    int messageCount() const { return count_; }

private:
    int count_ = 0;
};

// --- Services that receive Logger via constructor injection ---

class AuthService {
public:
    explicit AuthService(Logger& logger) : logger_(logger) {}

    void login(std::string_view user) {
        logger_.log(std::format("auth: user '{}' logged in", user));
    }

    void logout(std::string_view user) {
        logger_.log(std::format("auth: user '{}' logged out", user));
    }

private:
    Logger& logger_;
};

class OrderService {
public:
    explicit OrderService(Logger& logger) : logger_(logger) {}

    void placeOrder(int id) {
        logger_.log(std::format("orders: order #{} placed", id));
    }

private:
    Logger& logger_;
};

// --- Client code ---

int main() {
    // Single Logger instance, owned by main — no global state
    Logger logger;

    AuthService auth{logger};
    OrderService orders{logger};

    auth.login("alice");
    orders.placeOrder(1001);
    auth.logout("alice");

    std::cout << std::format("\nTotal messages logged: {}\n",
                             logger.messageCount());

    // In tests you could pass a MockLogger instead — impossible with a
    // Singleton because the concrete Logger is hard-wired everywhere.
}
