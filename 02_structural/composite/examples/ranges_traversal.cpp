#include <cstddef>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class FileSystemEntry {
public:
    virtual ~FileSystemEntry() = default;
    [[nodiscard]] virtual std::string name() const = 0;
    [[nodiscard]] virtual std::size_t size() const = 0;
    [[nodiscard]] virtual bool isDirectory()  const = 0;

    virtual void collectAll(
        std::vector<std::pair<const FileSystemEntry*, int>>& out,
        int depth = 0) const = 0;
};

class File : public FileSystemEntry {
public:
    File(std::string name, std::size_t size)
        : name_{std::move(name)}, size_{size} {}

    std::string name() const override { return name_; }
    std::size_t size() const override { return size_; }
    bool isDirectory()  const override { return false; }

    void collectAll(
        std::vector<std::pair<const FileSystemEntry*, int>>& out,
        int depth) const override {
        out.emplace_back(this, depth);
    }

private:
    std::string name_;
    std::size_t size_;
};

class Directory : public FileSystemEntry {
public:
    explicit Directory(std::string name) : name_{std::move(name)} {}

    std::string name() const override { return name_; }
    bool isDirectory()  const override { return true; }

    std::size_t size() const override {
        std::size_t total = 0;
        for (const auto& c : children_) total += c->size();
        return total;
    }

    void add(std::unique_ptr<FileSystemEntry> entry) {
        children_.push_back(std::move(entry));
    }

    void collectAll(
        std::vector<std::pair<const FileSystemEntry*, int>>& out,
        int depth) const override {
        out.emplace_back(this, depth);
        for (const auto& child : children_)
            child->collectAll(out, depth + 1);
    }

private:
    std::string name_;
    std::vector<std::unique_ptr<FileSystemEntry>> children_;
};

// Flatten the entire tree into a linear sequence of (entry, depth) pairs.
auto flatten(const FileSystemEntry& root) {
    std::vector<std::pair<const FileSystemEntry*, int>> entries;
    root.collectAll(entries);
    return entries;
}

int main() {
    auto root = std::make_unique<Directory>("project");
    root->add(std::make_unique<File>("README.md", 200));

    auto src = std::make_unique<Directory>("src");
    src->add(std::make_unique<File>("main.cpp", 3000));
    src->add(std::make_unique<File>("app.cpp", 2500));

    auto tests = std::make_unique<Directory>("tests");
    tests->add(std::make_unique<File>("test_app.cpp", 1500));

    root->add(std::move(src));
    root->add(std::move(tests));

    std::cout << "=== Indented tree (via flatten) ===\n\n";

    for (const auto& [entry, depth] : flatten(*root)) {
        std::string prefix(depth * 2, ' ');
        if (entry->isDirectory()) {
            std::cout << std::format("{}{}/  ({} bytes total)\n",
                                     prefix, entry->name(), entry->size());
        } else {
            std::cout << std::format("{}{} — {} bytes\n",
                                     prefix, entry->name(), entry->size());
        }
    }

    std::cout << std::format("\nTotal entries: {}\n", flatten(*root).size());
}
