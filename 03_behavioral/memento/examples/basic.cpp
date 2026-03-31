#include <format>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

class EditorMemento {
public:
    explicit EditorMemento(std::string content) : content_{std::move(content)} {}
    const std::string& content() const { return content_; }

private:
    std::string content_;
};

class TextEditor {
public:
    void type(const std::string& text) {
        content_ += text;
        std::cout << std::format("  Typed: \"{}\"\n", text);
    }

    EditorMemento save() const {
        std::cout << std::format("  Saved snapshot: \"{}\"\n", content_);
        return EditorMemento{content_};
    }

    void restore(const EditorMemento& memento) {
        content_ = memento.content();
        std::cout << std::format("  Restored to: \"{}\"\n", content_);
    }

    const std::string& content() const { return content_; }

private:
    std::string content_;
};

class History {
public:
    void push(EditorMemento memento) {
        snapshots_.push_back(std::move(memento));
    }

    std::optional<EditorMemento> pop() {
        if (snapshots_.empty()) return std::nullopt;
        auto memento = std::move(snapshots_.back());
        snapshots_.pop_back();
        return memento;
    }

private:
    std::vector<EditorMemento> snapshots_;
};

int main() {
    TextEditor editor;
    History    history;

    editor.type("Hello");
    history.push(editor.save());

    editor.type(", World");
    history.push(editor.save());

    editor.type("!!!");
    std::cout << std::format("\n  Current: \"{}\"\n\n", editor.content());

    std::cout << "--- Undo ---\n";
    if (auto m = history.pop()) {
        editor.restore(*m);
    }
    std::cout << std::format("  Current: \"{}\"\n\n", editor.content());

    std::cout << "--- Undo again ---\n";
    if (auto m = history.pop()) {
        editor.restore(*m);
    }
    std::cout << std::format("  Current: \"{}\"\n\n", editor.content());

    std::cout << "--- Undo (nothing left) ---\n";
    if (auto m = history.pop()) {
        editor.restore(*m);
    } else {
        std::cout << "  No more snapshots.\n";
    }
}
