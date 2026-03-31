#include <algorithm>
#include <format>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

using WeatherCallback = std::function<void(float, float)>;

class WeatherStation {
public:
    using Id = std::size_t;

    Id subscribe(WeatherCallback cb) {
        Id id = nextId_++;
        observers_.push_back({id, std::move(cb)});
        return id;
    }

    void unsubscribe(Id id) {
        std::erase_if(observers_,
                       [id](const auto& entry) { return entry.id == id; });
    }

    void setData(float temperature, float humidity) {
        temperature_ = temperature;
        humidity_    = humidity;
        std::cout << std::format("Station: temp={:.1f}°C, humidity={:.1f}%\n",
                                 temperature_, humidity_);
        notify();
    }

private:
    void notify() {
        for (const auto& [id, cb] : observers_) {
            cb(temperature_, humidity_);
        }
    }

    struct Entry {
        Id              id;
        WeatherCallback cb;
    };

    float temperature_{};
    float humidity_{};
    std::vector<Entry> observers_;
    Id nextId_{0};
};

int main() {
    WeatherStation station;

    auto phoneId = station.subscribe([](float t, float h) {
        std::cout << std::format("  [Phone]  {:.1f}°C / {:.1f}%\n", t, h);
    });

    station.subscribe([](float t, float h) {
        std::cout << std::format("  [Window] {:.1f}°C / {:.1f}%\n", t, h);
    });

    station.subscribe([](float t, float /*h*/) {
        if (t < 5.0f) {
            std::cout << "  [Alert]  Freezing warning!\n";
        }
    });

    station.setData(22.5f, 65.0f);
    std::cout << "\n";

    station.setData(3.0f, 90.0f);
    std::cout << "\n";

    std::cout << "--- Unsubscribe phone ---\n";
    station.unsubscribe(phoneId);
    station.setData(10.0f, 55.0f);
}
