// Policy-Based Design — SmartLogger example
// The logger's output destination and message format are injected as policies.

#include <chrono>
#include <concepts>
#include <format>
#include <iostream>
#include <string>
#include <string_view>

// ── Concepts constraining policies ──────────────────────────────────────────

template <typename T>
concept OutputPolicyConcept = requires(T t, std::string_view sv) {
    { t.write(sv) };
};

template <typename T>
concept FormatPolicyConcept = requires(T t, std::string_view sv) {
    { t.format(sv) } -> std::convertible_to<std::string>;
};

// ── Output policies ─────────────────────────────────────────────────────────

struct ConsoleOutput {
    void write(std::string_view text) const {
        std::cout << text << '\n';
    }
};

struct FileOutput {
    void write(std::string_view text) const {
        // In a real program, this would write to a file.
        std::cout << std::format("[FILE] {}\n", text);
    }
};

// ── Format policies ─────────────────────────────────────────────────────────

struct PlainFormat {
    std::string format(std::string_view msg) const {
        return std::string{msg};
    }
};

struct TimestampFormat {
    std::string format(std::string_view msg) const {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::floor<std::chrono::seconds>(now);
        return std::format("[{}] {}", time, msg);
    }
};

// ── Host class parameterized on policies ────────────────────────────────────

template <OutputPolicyConcept Output, FormatPolicyConcept Format>
class SmartLogger {
public:
    void log(std::string_view message) {
        auto formatted = formatter_.format(message);
        output_.write(formatted);
    }

private:
    Output output_;
    Format formatter_;
};

// ── Client code ─────────────────────────────────────────────────────────────

int main() {
    SmartLogger<ConsoleOutput, PlainFormat> plain_logger;
    std::cout << "=== Plain + Console ===\n";
    plain_logger.log("Application started");
    plain_logger.log("Processing request #42");

    std::cout << '\n';

    SmartLogger<ConsoleOutput, TimestampFormat> ts_logger;
    std::cout << "=== Timestamp + Console ===\n";
    ts_logger.log("Application started");
    ts_logger.log("Processing request #42");

    std::cout << '\n';

    SmartLogger<FileOutput, TimestampFormat> file_logger;
    std::cout << "=== Timestamp + File (simulated) ===\n";
    file_logger.log("Application started");
    file_logger.log("Processing request #42");
}
