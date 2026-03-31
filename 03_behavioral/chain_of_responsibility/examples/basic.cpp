#include <format>
#include <iostream>
#include <memory>
#include <string>

struct Ticket {
    std::string category;
    std::string description;
};

class SupportHandler {
public:
    virtual ~SupportHandler() = default;

    SupportHandler* setNext(std::unique_ptr<SupportHandler> next) {
        next_ = std::move(next);
        return next_.get();
    }

    virtual void handle(const Ticket& ticket) {
        if (next_) {
            next_->handle(ticket);
        } else {
            std::cout << std::format("[Unhandled] No handler for '{}': {}\n",
                                    ticket.category, ticket.description);
        }
    }

protected:
    std::unique_ptr<SupportHandler> next_;
};

class TechSupport : public SupportHandler {
public:
    void handle(const Ticket& ticket) override {
        if (ticket.category == "tech") {
            std::cout << std::format("[TechSupport] Handling: {}\n",
                                    ticket.description);
        } else {
            SupportHandler::handle(ticket);
        }
    }
};

class BillingSupport : public SupportHandler {
public:
    void handle(const Ticket& ticket) override {
        if (ticket.category == "billing") {
            std::cout << std::format("[BillingSupport] Handling: {}\n",
                                    ticket.description);
        } else {
            SupportHandler::handle(ticket);
        }
    }
};

class GeneralSupport : public SupportHandler {
public:
    void handle(const Ticket& ticket) override {
        std::cout << std::format("[GeneralSupport] Catch-all for '{}': {}\n",
                                ticket.category, ticket.description);
    }
};

int main() {
    auto tech    = std::make_unique<TechSupport>();
    auto billing = std::make_unique<BillingSupport>();
    auto general = std::make_unique<GeneralSupport>();

    // Build chain: tech → billing → general (catch-all)
    auto* b = tech->setNext(std::move(billing));
    b->setNext(std::move(general));

    SupportHandler* chain = tech.get();

    Ticket tickets[] = {
        {"tech",    "Laptop won't boot"},
        {"billing", "Overcharged on invoice"},
        {"sales",   "Need a product demo"},
        {"tech",    "VPN not connecting"},
    };

    for (const auto& t : tickets) {
        chain->handle(t);
    }
}
