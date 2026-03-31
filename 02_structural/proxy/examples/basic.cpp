#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>

// Subject interface.
class Image {
public:
    virtual ~Image() = default;
    virtual void display() = 0;
};

// RealSubject — expensive to create.
class HighResImage : public Image {
public:
    explicit HighResImage(std::string filename) : filename_{std::move(filename)} {
        loadFromDisk();
    }

    void display() override {
        std::cout << std::format("[HighResImage] Displaying \"{}\"\n", filename_);
    }

private:
    void loadFromDisk() {
        std::cout << std::format("[HighResImage] Loading \"{}\" from disk "
                                  "(expensive operation) ...\n", filename_);
    }

    std::string filename_;
};

// Virtual Proxy — delays creation until first use.
class ImageProxy : public Image {
public:
    explicit ImageProxy(std::string filename) : filename_{std::move(filename)} {}

    void display() override {
        if (!image_) {
            std::cout << std::format("[ImageProxy] First access — "
                                      "creating HighResImage for \"{}\"\n",
                                      filename_);
            image_ = std::make_unique<HighResImage>(filename_);
        }
        image_->display();
    }

private:
    std::string filename_;
    std::unique_ptr<HighResImage> image_;
};

int main() {
    std::cout << "=== Creating proxy (no loading yet) ===\n";
    ImageProxy proxy{"landscape_4k.png"};

    std::cout << "\n=== First display() — triggers lazy load ===\n";
    proxy.display();

    std::cout << "\n=== Second display() — no reload ===\n";
    proxy.display();

    std::cout << "\n=== Using polymorphic pointer ===\n";
    std::unique_ptr<Image> img = std::make_unique<ImageProxy>("portrait_8k.png");
    img->display();
    img->display();
}
