#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ---------- Abstract class ----------

class DataMiner {
public:
    virtual ~DataMiner() = default;

    void mine(const std::string& path) {
        std::cout << std::format("=== Mining: {} ===\n", path);
        openFile(path);
        auto raw = extractData();
        auto records = parseData(raw);
        analyzeData(records);
        sendReport(records);
        std::cout << '\n';
    }

protected:
    virtual void openFile(const std::string& path) = 0;
    virtual std::string extractData() = 0;
    virtual std::vector<std::string> parseData(const std::string& raw) = 0;

    void analyzeData(const std::vector<std::string>& records) {
        std::cout << std::format("  Analyzing {} records...\n", records.size());
    }

    void sendReport(const std::vector<std::string>& records) {
        std::cout << std::format("  Report: found {} entries, sent to dashboard.\n",
                                 records.size());
    }
};

// ---------- Concrete: CSV ----------

class CSVMiner : public DataMiner {
protected:
    void openFile(const std::string& path) override {
        std::cout << std::format("  Opening CSV file: {}\n", path);
    }

    std::string extractData() override {
        std::cout << "  Reading CSV rows...\n";
        return "Alice,30\nBob,25\nCharlie,35";
    }

    std::vector<std::string> parseData(const std::string& raw) override {
        std::cout << "  Parsing CSV (splitting on commas/newlines)...\n";
        std::vector<std::string> records;
        std::string token;
        for (char ch : raw) {
            if (ch == '\n') {
                records.push_back(token);
                token.clear();
            } else {
                token += ch;
            }
        }
        if (!token.empty()) records.push_back(token);
        return records;
    }
};

// ---------- Concrete: JSON ----------

class JSONMiner : public DataMiner {
protected:
    void openFile(const std::string& path) override {
        std::cout << std::format("  Opening JSON file: {}\n", path);
    }

    std::string extractData() override {
        std::cout << "  Reading JSON document...\n";
        return R"([{"name":"Alice"},{"name":"Bob"}])";
    }

    std::vector<std::string> parseData(const std::string& raw) override {
        std::cout << std::format("  Parsing JSON ({} chars)...\n", raw.size());
        return {"Alice", "Bob"};
    }
};

// ---------- Demo ----------

int main() {
    std::vector<std::unique_ptr<DataMiner>> miners;
    miners.push_back(std::make_unique<CSVMiner>());
    miners.push_back(std::make_unique<JSONMiner>());

    std::vector<std::string> files = {"data/sales.csv", "data/users.json"};

    for (std::size_t i = 0; i < miners.size(); ++i) {
        miners[i]->mine(files[i]);
    }
}
