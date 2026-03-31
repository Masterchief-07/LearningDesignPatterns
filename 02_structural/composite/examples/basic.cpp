#include <cstddef>
#include <format>
#include <iostream>
#include <memory>
#include <numeric>
#include <string>
#include <string_view>
#include <vector>

class FileSystemEntry {
public:
    virtual ~FileSystemEntry() = default;
    [[nodiscard]] virtual std::string name() const = 0;
    [[nodiscard]] virtual std::size_t size() const = 0;
    virtual void print(int indent = 0) const = 0;
};

// Leaf.
class File : public FileSystemEntry {
public:
    File(std::string name, std::size_t size)
        : name_{std::move(name)}, size_{size} {}

    std::string name() const override { return name_; }
    std::size_t size() const override { return size_; }

    void print(int indent) const override {
        std::cout << std::format("{:{}}{} ({} bytes)\n", "", indent, name_, size_);
    }

private:
    std::string name_;
    std::size_t size_;
};

// Composite.
class Directory : public FileSystemEntry {
public:
    explicit Directory(std::string name) : name_{std::move(name)} {}

    std::string name() const override { return name_; }

    std::size_t size() const override {
        return std::accumulate(
            children_.begin(), children_.end(), std::size_t{0},
            [](std::size_t sum, const auto& child) { return sum + child->size(); });
    }

    void add(std::unique_ptr<FileSystemEntry> entry) {
        children_.push_back(std::move(entry));
    }

    void print(int indent) const override {
        std::cout << std::format("{:{}}{}/\n", "", indent, name_);
        for (const auto& child : children_)
            child->print(indent + 2);
    }

private:
    std::string name_;
    std::vector<std::unique_ptr<FileSystemEntry>> children_;
};

int main() {
    auto root = std::make_unique<Directory>("root");

    root->add(std::make_unique<File>("readme.txt", 120));
    root->add(std::make_unique<File>("CMakeLists.txt", 450));

    auto src = std::make_unique<Directory>("src");
    src->add(std::make_unique<File>("main.cpp", 2400));
    src->add(std::make_unique<File>("utils.cpp", 1800));

    auto include = std::make_unique<Directory>("include");
    include->add(std::make_unique<File>("utils.h", 600));

    src->add(std::move(include));
    root->add(std::move(src));

    root->print();

    std::cout << std::format("\nTotal size: {} bytes\n", root->size());
}
