#include <format>
#include <iostream>
#include <string>
#include <string_view>

// Subsystem classes — each has its own interface.

class Amplifier {
public:
    void on()  { std::cout << "[Amplifier] ON\n"; }
    void off() { std::cout << "[Amplifier] OFF\n"; }
    void setVolume(int level) {
        std::cout << std::format("[Amplifier] Volume set to {}\n", level);
    }
};

class DVDPlayer {
public:
    void on()  { std::cout << "[DVDPlayer] ON\n"; }
    void off() { std::cout << "[DVDPlayer] OFF\n"; }
    void play(std::string_view title) {
        std::cout << std::format("[DVDPlayer] Playing \"{}\"\n", title);
    }
    void stop() { std::cout << "[DVDPlayer] Stopped\n"; }
};

class Projector {
public:
    void on()  { std::cout << "[Projector] ON\n"; }
    void off() { std::cout << "[Projector] OFF\n"; }
    void wideScreenMode() {
        std::cout << "[Projector] Wide-screen mode enabled\n";
    }
};

class Lights {
public:
    void on()  { std::cout << "[Lights] ON\n"; }
    void off() { std::cout << "[Lights] OFF\n"; }
    void dim(int level) {
        std::cout << std::format("[Lights] Dimmed to {}%\n", level);
    }
};

// Facade — one simple interface to the whole subsystem.
class HomeTheaterFacade {
public:
    void watchMovie(std::string_view title) {
        std::cout << std::format(">>> Getting ready to watch \"{}\" ...\n", title);
        lights_.dim(10);
        projector_.on();
        projector_.wideScreenMode();
        amp_.on();
        amp_.setVolume(7);
        dvd_.on();
        dvd_.play(title);
        std::cout << ">>> Enjoy the movie!\n";
    }

    void endMovie() {
        std::cout << "\n>>> Shutting down theater ...\n";
        dvd_.stop();
        dvd_.off();
        amp_.off();
        projector_.off();
        lights_.on();
        std::cout << ">>> Goodnight!\n";
    }

private:
    Amplifier  amp_;
    DVDPlayer  dvd_;
    Projector  projector_;
    Lights     lights_;
};

int main() {
    HomeTheaterFacade theater;

    theater.watchMovie("The Matrix");
    theater.endMovie();
}
