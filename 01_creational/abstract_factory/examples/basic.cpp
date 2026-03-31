#include <format>
#include <iostream>
#include <memory>
#include <string>

// --- Abstract products ---

class Button {
public:
    virtual ~Button() = default;
    virtual void render() const = 0;
};

class Checkbox {
public:
    virtual ~Checkbox() = default;
    virtual void render() const = 0;
};

// --- Concrete products: Windows family ---

class WindowsButton : public Button {
public:
    void render() const override {
        std::cout << std::format("[Windows Button] rendered with Win32 style\n");
    }
};

class WindowsCheckbox : public Checkbox {
public:
    void render() const override {
        std::cout << std::format("[Windows Checkbox] rendered with Win32 style\n");
    }
};

// --- Concrete products: Linux family ---

class LinuxButton : public Button {
public:
    void render() const override {
        std::cout << std::format("[Linux Button] rendered with GTK style\n");
    }
};

class LinuxCheckbox : public Checkbox {
public:
    void render() const override {
        std::cout << std::format("[Linux Checkbox] rendered with GTK style\n");
    }
};

// --- Abstract factory ---

class UIFactory {
public:
    virtual ~UIFactory() = default;
    virtual std::unique_ptr<Button> createButton() const = 0;
    virtual std::unique_ptr<Checkbox> createCheckbox() const = 0;
};

// --- Concrete factories ---

class WindowsFactory : public UIFactory {
public:
    std::unique_ptr<Button> createButton() const override {
        return std::make_unique<WindowsButton>();
    }
    std::unique_ptr<Checkbox> createCheckbox() const override {
        return std::make_unique<WindowsCheckbox>();
    }
};

class LinuxFactory : public UIFactory {
public:
    std::unique_ptr<Button> createButton() const override {
        return std::make_unique<LinuxButton>();
    }
    std::unique_ptr<Checkbox> createCheckbox() const override {
        return std::make_unique<LinuxCheckbox>();
    }
};

// --- Client code ---

void buildUI(const UIFactory& factory) {
    auto button = factory.createButton();
    auto checkbox = factory.createCheckbox();

    std::cout << "Building UI:\n";
    button->render();
    checkbox->render();
    std::cout << "\n";
}

int main() {
    std::cout << "=== Windows platform ===\n";
    WindowsFactory winFactory;
    buildUI(winFactory);

    std::cout << "=== Linux platform ===\n";
    LinuxFactory linuxFactory;
    buildUI(linuxFactory);
}
