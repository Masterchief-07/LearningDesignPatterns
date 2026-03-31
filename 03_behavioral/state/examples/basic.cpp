#include <format>
#include <iostream>
#include <memory>
#include <string>

class TCPConnection;

// ---------- State interface ----------

class ConnectionState {
public:
    virtual ~ConnectionState() = default;
    virtual void open(TCPConnection& conn)  = 0;
    virtual void close(TCPConnection& conn) = 0;
    virtual void send(TCPConnection& conn, const std::string& data) = 0;
    virtual std::string name() const = 0;
};

// ---------- Context ----------

class TCPConnection {
public:
    explicit TCPConnection(std::unique_ptr<ConnectionState> initial)
        : state_{std::move(initial)} {}

    void changeState(std::unique_ptr<ConnectionState> s) {
        std::cout << std::format("  [transition] {} -> {}\n", state_->name(), s->name());
        state_ = std::move(s);
    }

    void open()                        { state_->open(*this); }
    void close()                       { state_->close(*this); }
    void send(const std::string& data) { state_->send(*this, data); }
    std::string currentState() const   { return state_->name(); }

private:
    std::unique_ptr<ConnectionState> state_;
};

// ---------- Concrete states ----------

class EstablishedState : public ConnectionState {
public:
    void open(TCPConnection&) override {
        std::cout << "  Already established.\n";
    }
    void close(TCPConnection& conn) override;
    void send(TCPConnection&, const std::string& data) override {
        std::cout << std::format("  Sending \"{}\" over established connection.\n", data);
    }
    std::string name() const override { return "Established"; }
};

class ListeningState : public ConnectionState {
public:
    void open(TCPConnection& conn) override {
        std::cout << "  Connection request received — establishing.\n";
        conn.changeState(std::make_unique<EstablishedState>());
    }
    void close(TCPConnection& conn) override;
    void send(TCPConnection&, const std::string&) override {
        std::cout << "  Cannot send — still listening.\n";
    }
    std::string name() const override { return "Listening"; }
};

class ClosedState : public ConnectionState {
public:
    void open(TCPConnection& conn) override {
        std::cout << "  Opening connection — now listening.\n";
        conn.changeState(std::make_unique<ListeningState>());
    }
    void close(TCPConnection&) override {
        std::cout << "  Already closed.\n";
    }
    void send(TCPConnection&, const std::string&) override {
        std::cout << "  Cannot send — connection is closed.\n";
    }
    std::string name() const override { return "Closed"; }
};

void EstablishedState::close(TCPConnection& conn) {
    std::cout << "  Closing connection.\n";
    conn.changeState(std::make_unique<ClosedState>());
}

void ListeningState::close(TCPConnection& conn) {
    std::cout << "  Stopping listener.\n";
    conn.changeState(std::make_unique<ClosedState>());
}

// ---------- Demo ----------

int main() {
    TCPConnection conn{std::make_unique<ClosedState>()};

    std::cout << std::format("State: {}\n", conn.currentState());

    std::cout << "\n> open()\n";
    conn.open();

    std::cout << "\n> open()  (accept connection)\n";
    conn.open();

    std::cout << std::format("\nState: {}\n", conn.currentState());

    std::cout << "\n> send(\"hello\")\n";
    conn.send("hello");

    std::cout << "\n> close()\n";
    conn.close();

    std::cout << "\n> send(\"world\")  (should fail)\n";
    conn.send("world");

    std::cout << std::format("\nFinal state: {}\n", conn.currentState());
}
