#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

// Target interface the client expects.
class MediaPlayer {
public:
    virtual ~MediaPlayer() = default;
    virtual void play(std::string_view filename) = 0;
};

// Adaptee — existing class with an incompatible interface.
class VlcPlayer {
public:
    void playVlc(std::string_view filename) {
        std::cout << std::format("[VlcPlayer] Playing VLC file: {}\n", filename);
    }
};

// Object Adapter — wraps VlcPlayer behind the MediaPlayer interface.
class VlcAdapter : public MediaPlayer {
public:
    VlcAdapter() : vlc_{std::make_unique<VlcPlayer>()} {}

    void play(std::string_view filename) override {
        std::cout << std::format("[VlcAdapter] Adapting call for: {}\n", filename);
        vlc_->playVlc(filename);
    }

private:
    std::unique_ptr<VlcPlayer> vlc_;
};

// A second adaptee to show the pattern scales.
class WavPlayer {
public:
    void playWav(std::string_view filename) {
        std::cout << std::format("[WavPlayer] Playing WAV file: {}\n", filename);
    }
};

class WavAdapter : public MediaPlayer {
public:
    WavAdapter() : wav_{std::make_unique<WavPlayer>()} {}

    void play(std::string_view filename) override {
        std::cout << std::format("[WavAdapter] Adapting call for: {}\n", filename);
        wav_->playWav(filename);
    }

private:
    std::unique_ptr<WavPlayer> wav_;
};

// Client code works only with the Target interface.
void clientCode(MediaPlayer& player, std::string_view filename) {
    player.play(filename);
}

int main() {
    VlcAdapter vlc;
    WavAdapter wav;

    std::cout << "--- Playing through adapters ---\n";
    clientCode(vlc, "movie.vlc");
    clientCode(wav, "song.wav");

    std::cout << "\n--- Using polymorphic pointer ---\n";
    std::unique_ptr<MediaPlayer> player = std::make_unique<VlcAdapter>();
    player->play("documentary.vlc");
}
