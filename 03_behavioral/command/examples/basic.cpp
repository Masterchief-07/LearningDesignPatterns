#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class TextDocument {
public:
    void insert(size_t pos, const std::string& text) {
        content_.insert(pos, text);
    }

    std::string erase(size_t pos, size_t len) {
        std::string removed = content_.substr(pos, len);
        content_.erase(pos, len);
        return removed;
    }

    const std::string& str() const { return content_; }

private:
    std::string content_;
};

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo()    = 0;
};

class InsertTextCommand : public Command {
public:
    InsertTextCommand(TextDocument& doc, size_t pos, std::string text)
        : doc_{doc}, pos_{pos}, text_{std::move(text)} {}

    void execute() override {
        doc_.insert(pos_, text_);
        std::cout << std::format("  [insert] '{}' at {}\n", text_, pos_);
    }

    void undo() override {
        doc_.erase(pos_, text_.size());
        std::cout << std::format("  [undo insert] removed '{}' at {}\n",
                                 text_, pos_);
    }

private:
    TextDocument& doc_;
    size_t pos_;
    std::string text_;
};

class DeleteTextCommand : public Command {
public:
    DeleteTextCommand(TextDocument& doc, size_t pos, size_t length)
        : doc_{doc}, pos_{pos}, length_{length} {}

    void execute() override {
        deleted_ = doc_.erase(pos_, length_);
        std::cout << std::format("  [delete] '{}' at {}\n", deleted_, pos_);
    }

    void undo() override {
        doc_.insert(pos_, deleted_);
        std::cout << std::format("  [undo delete] restored '{}' at {}\n",
                                 deleted_, pos_);
    }

private:
    TextDocument& doc_;
    size_t pos_;
    size_t length_;
    std::string deleted_;
};

class Editor {
public:
    explicit Editor(TextDocument& doc) : doc_{doc} {}

    void executeCommand(std::unique_ptr<Command> cmd) {
        cmd->execute();
        history_.push_back(std::move(cmd));
        printState();
    }

    void undo() {
        if (history_.empty()) {
            std::cout << "  [undo] nothing to undo\n";
            return;
        }
        history_.back()->undo();
        history_.pop_back();
        printState();
    }

private:
    void printState() const {
        std::cout << std::format("  Document: \"{}\"\n\n", doc_.str());
    }

    TextDocument& doc_;
    std::vector<std::unique_ptr<Command>> history_;
};

int main() {
    TextDocument doc;
    Editor editor{doc};

    std::cout << "--- Execute commands ---\n";
    editor.executeCommand(
        std::make_unique<InsertTextCommand>(doc, 0, "Hello, World!"));
    editor.executeCommand(
        std::make_unique<InsertTextCommand>(doc, 7, "Beautiful "));
    editor.executeCommand(
        std::make_unique<DeleteTextCommand>(doc, 17, 6));

    std::cout << "--- Undo twice ---\n";
    editor.undo();
    editor.undo();
}
