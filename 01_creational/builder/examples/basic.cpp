#include <format>
#include <iostream>
#include <string>

// --- Builder interface ---

class HtmlBuilder {
public:
    HtmlBuilder& addHeading(std::string_view text, int level = 1) {
        html_ += std::format("<h{}>{}</h{}>\n", level, text, level);
        return *this;
    }

    HtmlBuilder& addParagraph(std::string_view text) {
        html_ += std::format("<p>{}</p>\n", text);
        return *this;
    }

    HtmlBuilder& addImage(std::string_view url, std::string_view alt = "") {
        html_ += std::format("<img src=\"{}\" alt=\"{}\" />\n", url, alt);
        return *this;
    }

    HtmlBuilder& addHorizontalRule() {
        html_ += "<hr />\n";
        return *this;
    }

    std::string result() const {
        return std::format("<html>\n<body>\n{}</body>\n</html>\n", html_);
    }

    void reset() { html_.clear(); }

private:
    std::string html_;
};

// --- Director ---

class ReportDirector {
public:
    std::string buildReport(std::string_view title, std::string_view body) {
        HtmlBuilder builder;
        builder.addHeading(title)
               .addHorizontalRule()
               .addParagraph(body)
               .addImage("chart.png", "Quarterly chart")
               .addHorizontalRule()
               .addParagraph("End of report.");
        return builder.result();
    }
};

// --- Client code ---

int main() {
    ReportDirector director;
    std::string html = director.buildReport(
        "Q1 2025 Sales Report",
        "Revenue grew 12% compared to Q4 2024."
    );

    std::cout << html;

    std::cout << "\n--- Manual build (no director) ---\n\n";

    HtmlBuilder manual;
    manual.addHeading("My Page", 2)
          .addParagraph("Built step by step.");
    std::cout << manual.result();
}
