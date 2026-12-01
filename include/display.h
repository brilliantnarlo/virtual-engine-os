#ifndef VIRTUAL_ENGINE_DISPLAY_H
#define VIRTUAL_ENGINE_DISPLAY_H
#include <cstdint>
#include <memory>
namespace VirtualEngine {
class Display {
public:
    Display();
    ~Display();
    void setPixel(unsigned x, unsigned y, uint8_t color);
    void putCharacter(uint8_t character);
    bool pump();
    void waitUntilClosed();
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
}
#endif
