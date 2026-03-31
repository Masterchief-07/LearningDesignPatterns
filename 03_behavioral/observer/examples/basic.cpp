#include <algorithm>
#include <format>
#include <iostream>
#include <string>
#include <vector>

class WeatherObserver {
public:
    virtual ~WeatherObserver() = default;
    virtual void update(float temperature, float humidity) = 0;
};

class WeatherStation {
public:
    void subscribe(WeatherObserver* obs) {
        observers_.push_back(obs);
    }

    void unsubscribe(WeatherObserver* obs) {
        std::erase(observers_, obs);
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
        for (auto* obs : observers_) {
            obs->update(temperature_, humidity_);
        }
    }

    float temperature_{};
    float humidity_{};
    std::vector<WeatherObserver*> observers_;
};

class PhoneDisplay : public WeatherObserver {
public:
    explicit PhoneDisplay(std::string label) : label_{std::move(label)} {}

    void update(float temperature, float humidity) override {
        std::cout << std::format("  [{}] {:.1f}°C / {:.1f}%\n",
                                 label_, temperature, humidity);
    }

private:
    std::string label_;
};

class WindowDisplay : public WeatherObserver {
public:
    void update(float temperature, float humidity) override {
        std::cout << std::format("  [WindowDisplay] Temp: {:.1f}°C  Humidity: {:.1f}%\n",
                                 temperature, humidity);
    }
};

int main() {
    WeatherStation station;

    PhoneDisplay  phone{"Phone"};
    WindowDisplay window;

    station.subscribe(&phone);
    station.subscribe(&window);

    station.setData(22.5f, 65.0f);
    std::cout << "\n";

    station.setData(18.3f, 72.4f);
    std::cout << "\n";

    std::cout << "--- Unsubscribe phone ---\n";
    station.unsubscribe(&phone);
    station.setData(15.0f, 80.0f);
}
