#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// --- Product hierarchy ---

class Document {
public:
    virtual ~Document() = default;
    virtual void open() = 0;
    virtual std::string name() const = 0;
};

class TextDocument : public Document {
public:
    void open() override {
        std::cout << std::format("Opening text document: {}\n", name());
    }
    std::string name() const override { return "Untitled.txt"; }
};

class SpreadsheetDocument : public Document {
public:
    void open() override {
        std::cout << std::format("Opening spreadsheet: {}\n", name());
    }
    std::string name() const override { return "Untitled.xlsx"; }
};

// --- Creator hierarchy ---

class Application {
public:
    virtual ~Application() = default;

    virtual std::unique_ptr<Document> createDocument() = 0;

    void newDocument() {
        auto doc = createDocument();
        docs_.push_back(std::move(doc));
        docs_.back()->open();
    }

private:
    std::vector<std::unique_ptr<Document>> docs_;
};

class TextApp : public Application {
public:
    std::unique_ptr<Document> createDocument() override {
        return std::make_unique<TextDocument>();
    }
};

class SpreadsheetApp : public Application {
public:
    std::unique_ptr<Document> createDocument() override {
        return std::make_unique<SpreadsheetDocument>();
    }
};

// --- Client code ---

void useApplication(Application& app) {
    std::cout << "Creating a new document...\n";
    app.newDocument();
}

int main() {
    TextApp textApp;
    SpreadsheetApp spreadsheetApp;

    useApplication(textApp);
    useApplication(spreadsheetApp);
}
