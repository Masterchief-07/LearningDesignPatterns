#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class User;

class ChatRoom {
public:
    void addUser(std::shared_ptr<User> user);
    void sendMessage(const std::string& message, const User* sender);

private:
    std::vector<std::shared_ptr<User>> users_;
};

class User {
public:
    User(std::string name, ChatRoom& room)
        : name_{std::move(name)}, room_{&room} {}

    const std::string& name() const { return name_; }

    void send(const std::string& message) const {
        std::cout << std::format("[{}] sends: \"{}\"\n", name_, message);
        room_->sendMessage(message, this);
    }

    void receive(const std::string& sender, const std::string& message) const {
        std::cout << std::format("  {} received from {}: \"{}\"\n",
                                 name_, sender, message);
    }

private:
    std::string name_;
    ChatRoom*   room_;
};

void ChatRoom::addUser(std::shared_ptr<User> user) {
    std::cout << std::format("* {} joined the room\n", user->name());
    users_.push_back(std::move(user));
}

void ChatRoom::sendMessage(const std::string& message, const User* sender) {
    for (const auto& user : users_) {
        if (user.get() != sender) {
            user->receive(sender->name(), message);
        }
    }
}

int main() {
    ChatRoom room;

    auto alice = std::make_shared<User>("Alice", room);
    auto bob   = std::make_shared<User>("Bob",   room);
    auto carol = std::make_shared<User>("Carol", room);

    room.addUser(alice);
    room.addUser(bob);
    room.addUser(carol);

    std::cout << "\n";
    alice->send("Hey everyone!");
    std::cout << "\n";
    bob->send("Hi Alice!");
    std::cout << "\n";
    carol->send("Hello from Carol.");
}
