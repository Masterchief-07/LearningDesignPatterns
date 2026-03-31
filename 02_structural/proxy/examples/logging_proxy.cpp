#include <chrono>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

// Subject interface.
class Database {
public:
    virtual ~Database() = default;
    virtual std::string query(std::string_view sql) = 0;
};

// RealSubject.
class RealDatabase : public Database {
public:
    std::string query(std::string_view sql) override {
        return std::format("ResultSet for [{}]", sql);
    }
};

// Logging Proxy — logs every query before forwarding.
class LoggingDatabaseProxy : public Database {
public:
    explicit LoggingDatabaseProxy(std::unique_ptr<Database> real)
        : real_{std::move(real)} {}

    std::string query(std::string_view sql) override {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::floor<std::chrono::seconds>(now);

        log_.emplace_back(std::format("[{}] QUERY: {}", time, sql));
        std::cout << std::format("[LoggingProxy] Executing: {}\n", sql);

        return real_->query(sql);
    }

    void printLog() const {
        std::cout << "\n=== Query log ===\n";
        for (const auto& entry : log_)
            std::cout << "  " << entry << "\n";
        std::cout << std::format("Total queries: {}\n", log_.size());
    }

private:
    std::unique_ptr<Database> real_;
    std::vector<std::string> log_;
};

int main() {
    auto realDb = std::make_unique<RealDatabase>();
    LoggingDatabaseProxy db{std::move(realDb)};

    auto r1 = db.query("SELECT * FROM users");
    std::cout << std::format("  Result: {}\n\n", r1);

    auto r2 = db.query("SELECT name FROM products WHERE price > 100");
    std::cout << std::format("  Result: {}\n\n", r2);

    auto r3 = db.query("INSERT INTO orders (user_id, total) VALUES (42, 99.95)");
    std::cout << std::format("  Result: {}\n", r3);

    db.printLog();
}
