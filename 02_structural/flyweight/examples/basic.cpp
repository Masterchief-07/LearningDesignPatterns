#include <cstddef>
#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

// Flyweight — stores intrinsic (shared) state.
class CharacterStyle {
public:
    CharacterStyle(std::string font, int size, std::string color)
        : font_{std::move(font)}, size_{size}, color_{std::move(color)} {}

    void render(char ch, int row, int col) const {
        std::cout << std::format("  '{}' at ({},{})  [font={}, size={}, color={}]\n",
                                  ch, row, col, font_, size_, color_);
    }

    std::string key() const {
        return std::format("{}_{}{}", font_, size_, color_);
    }

private:
    std::string font_;
    int         size_;
    std::string color_;
};

// FlyweightFactory — caches and reuses CharacterStyle instances.
class CharacterStyleFactory {
public:
    std::shared_ptr<CharacterStyle> get(
            std::string_view font, int size, std::string_view color) {
        auto key = std::format("{}_{}{}", font, size, color);
        auto it = cache_.find(key);
        if (it != cache_.end()) return it->second;

        auto style = std::make_shared<CharacterStyle>(
            std::string{font}, size, std::string{color});
        cache_[key] = style;
        return style;
    }

    std::size_t cacheSize() const { return cache_.size(); }

private:
    std::unordered_map<std::string, std::shared_ptr<CharacterStyle>> cache_;
};

// Extrinsic state held by the client.
struct Character {
    char ch;
    int  row;
    int  col;
    std::shared_ptr<CharacterStyle> style;

    void render() const { style->render(ch, row, col); }
};

int main() {
    CharacterStyleFactory factory;

    // Simulate a document: many characters, few unique styles.
    std::vector<Character> document;

    std::string_view text = "Hello, Flyweight Pattern!";
    int col = 0;
    for (char ch : text) {
        // Most characters share "Arial/12/black"; punctuation uses "Arial/12/red".
        auto style = (ch == ',' || ch == '!')
            ? factory.get("Arial", 12, "red")
            : factory.get("Arial", 12, "black");
        document.push_back({ch, 0, col++, style});
    }

    // Add a second line with a different font.
    std::string_view line2 = "Shared styles save memory.";
    col = 0;
    for (char ch : line2) {
        document.push_back({ch, 1, col++, factory.get("Mono", 10, "blue")});
    }

    std::cout << "=== Document rendering ===\n";
    for (const auto& c : document) c.render();

    std::cout << std::format(
        "\nTotal characters: {}\n"
        "Unique styles (cached): {}\n"
        "Memory saved by sharing styles rather than duplicating them.\n",
        document.size(), factory.cacheSize());
}
