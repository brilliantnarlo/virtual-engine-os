#ifndef VIRTUAL_ENGINE_PC_H
#define VIRTUAL_ENGINE_PC_H
#include <array>
#include <cstdint>
#include <string>
#include <vector>
#include <memory>
namespace VirtualEngine {
class Display;
class PC {
public:
    PC();
    ~PC();
    void loadBootSector(const std::string& path);
    void run();
private:
    std::array<uint8_t, 1024 * 1024> memory{};
    std::array<uint16_t, 8> reg{}; // AX, CX, DX, BX, SP, BP, SI, DI
    std::vector<uint8_t> disk;
    std::unique_ptr<Display> display;
    uint16_t cs = 0, ds = 0, es = 0, ss = 0, ip = 0x7c00;
    bool carry = false, zero = false, direction = false;
    uint8_t fetch();
    uint16_t fetchWord();
    void setByteRegister(unsigned index, uint8_t value);
    void push(uint16_t value);
    uint16_t pop();
};
}
#endif
