// Pimpl idiom — basic example
//
// In a real project, Widget's Impl would live in widget.cpp (not the header).
// Here we keep everything in one file for convenience; the separation is
// marked with comments so you can see what goes where.

#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

// ── would be in widget.hpp ──────────────────────────────────────────────────

class Widget {
public:
    explicit Widget(std::string_view title = "Untitled", int width = 80);
    ~Widget();

    Widget(Widget&&) noexcept;
    Widget& operator=(Widget&&) noexcept;

    void setTitle(std::string_view title);
    void setWidth(int width);
    void draw() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// ── would be in widget.cpp ──────────────────────────────────────────────────

struct Widget::Impl {
    std::string title;
    int width;

    Impl(std::string_view t, int w) : title{t}, width{w} {}
};

Widget::Widget(std::string_view title, int width)
    : impl_{std::make_unique<Impl>(title, width)} {}

Widget::~Widget() = default;

Widget::Widget(Widget&&) noexcept = default;
Widget& Widget::operator=(Widget&&) noexcept = default;

void Widget::setTitle(std::string_view title) {
    impl_->title = title;
}

void Widget::setWidth(int width) {
    impl_->width = width;
}

void Widget::draw() const {
    std::string border(static_cast<std::size_t>(impl_->width), '-');
    std::cout << std::format("+{}+\n", border);
    std::cout << std::format("| {:<{}} |\n", impl_->title,
                             impl_->width - 2);
    std::cout << std::format("+{}+\n", border);
}

// ── client code ─────────────────────────────────────────────────────────────

int main() {
    Widget w{"My App"};
    w.draw();

    std::cout << '\n';

    w.setTitle("Dashboard");
    w.setWidth(40);
    w.draw();

    std::cout << '\n';

    Widget w2 = std::move(w);
    w2.setTitle("Moved Widget");
    w2.draw();
}
