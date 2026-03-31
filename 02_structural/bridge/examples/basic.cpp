#include <algorithm>
#include <format>
#include <iostream>
#include <memory>
#include <string>

// Implementor interface.
class Device {
public:
    virtual ~Device() = default;
    virtual void powerOn()  = 0;
    virtual void powerOff() = 0;
    virtual void setVolume(int vol) = 0;
    [[nodiscard]] virtual int  volume() const = 0;
    [[nodiscard]] virtual bool isOn()   const = 0;
    [[nodiscard]] virtual std::string name() const = 0;
};

// ConcreteImplementor: TV
class TV : public Device {
public:
    void powerOn()  override { on_ = true;  std::cout << "[TV] Power ON\n"; }
    void powerOff() override { on_ = false; std::cout << "[TV] Power OFF\n"; }

    void setVolume(int vol) override {
        vol_ = std::clamp(vol, 0, 100);
        std::cout << std::format("[TV] Volume set to {}\n", vol_);
    }

    int  volume() const override { return vol_; }
    bool isOn()   const override { return on_; }
    std::string name() const override { return "TV"; }

private:
    bool on_{false};
    int  vol_{30};
};

// ConcreteImplementor: Radio
class Radio : public Device {
public:
    void powerOn()  override { on_ = true;  std::cout << "[Radio] Power ON\n"; }
    void powerOff() override { on_ = false; std::cout << "[Radio] Power OFF\n"; }

    void setVolume(int vol) override {
        vol_ = std::clamp(vol, 0, 100);
        std::cout << std::format("[Radio] Volume set to {}\n", vol_);
    }

    int  volume() const override { return vol_; }
    bool isOn()   const override { return on_; }
    std::string name() const override { return "Radio"; }

private:
    bool on_{false};
    int  vol_{20};
};

// Abstraction.
class RemoteControl {
public:
    explicit RemoteControl(std::unique_ptr<Device> dev)
        : device_{std::move(dev)} {}
    virtual ~RemoteControl() = default;

    void togglePower() {
        if (device_->isOn()) device_->powerOff();
        else                 device_->powerOn();
    }

    void volumeUp()   { device_->setVolume(device_->volume() + 10); }
    void volumeDown() { device_->setVolume(device_->volume() - 10); }

    void status() const {
        std::cout << std::format("[Remote] {} is {} | volume {}\n",
            device_->name(),
            device_->isOn() ? "ON" : "OFF",
            device_->volume());
    }

protected:
    std::unique_ptr<Device> device_;
};

// RefinedAbstraction.
class AdvancedRemote : public RemoteControl {
public:
    using RemoteControl::RemoteControl;

    void mute() {
        std::cout << std::format("[AdvancedRemote] Muting {}\n", device_->name());
        device_->setVolume(0);
    }
};

int main() {
    std::cout << "=== TV with AdvancedRemote ===\n";
    AdvancedRemote tvRemote{std::make_unique<TV>()};
    tvRemote.togglePower();
    tvRemote.volumeUp();
    tvRemote.status();
    tvRemote.mute();
    tvRemote.status();

    std::cout << "\n=== Radio with basic RemoteControl ===\n";
    RemoteControl radioRemote{std::make_unique<Radio>()};
    radioRemote.togglePower();
    radioRemote.volumeUp();
    radioRemote.volumeUp();
    radioRemote.status();
    radioRemote.togglePower();
    radioRemote.status();
}
