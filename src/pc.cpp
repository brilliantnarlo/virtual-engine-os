#include "pc.h"
#include "display.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <iterator>
namespace VirtualEngine {
PC::PC() = default;
PC::~PC() = default;
void PC::loadBootSector(const std::string& path) {
    std::ifstream image(path, std::ios::binary);
    if (!image) throw std::runtime_error("cannot open disk image: " + path);
    disk.assign(std::istreambuf_iterator<char>(image), std::istreambuf_iterator<char>());
    if (disk.size() < 512) throw std::runtime_error("disk image is smaller than 512 bytes");
    std::copy_n(disk.begin(), 512, memory.begin() + 0x7c00);
    if (memory[0x7dfe] != 0x55 || memory[0x7dff] != 0xaa)
        throw std::runtime_error("missing boot signature 55 AA");
    reg[2] = 0x80;
}
uint8_t PC::fetch() {
    const auto address = (static_cast<uint32_t>(cs) * 16 + ip) & 0xfffff;
    ++ip;
    return memory[address];
}
uint16_t PC::fetchWord() {
    const auto low = fetch();
    return static_cast<uint16_t>(low | (static_cast<uint16_t>(fetch()) << 8));
}
void PC::setByteRegister(unsigned index, uint8_t value) {
    auto& word = reg[index & 3];
    if (index < 4) word = static_cast<uint16_t>((word & 0xff00) | value);
    else word = static_cast<uint16_t>((word & 0x00ff) | (value << 8));
}
void PC::push(uint16_t value) {
    reg[4] = static_cast<uint16_t>(reg[4] - 2);
    const auto address = (static_cast<uint32_t>(ss) * 16 + reg[4]) & 0xfffff;
    memory[address] = static_cast<uint8_t>(value);
    memory[(address + 1) & 0xfffff] = static_cast<uint8_t>(value >> 8);
}
uint16_t PC::pop() {
    const auto address = (static_cast<uint32_t>(ss) * 16 + reg[4]) & 0xfffff;
    const auto value = static_cast<uint16_t>(memory[address] | (memory[(address + 1) & 0xfffff] << 8));
    reg[4] = static_cast<uint16_t>(reg[4] + 2);
    return value;
}
void PC::run() {
    for (unsigned long steps = 0; steps < 10000000; ++steps) {
        if (display && (steps % 1024 == 0) && !display->pump()) return;
        const uint16_t address = ip;
        const auto opcode = fetch();
        if (opcode >= 0xb0 && opcode <= 0xb7) setByteRegister(opcode - 0xb0, fetch());
        else if (opcode >= 0xb8 && opcode <= 0xbf) reg[opcode - 0xb8] = fetchWord();
        else if (opcode >= 0x40 && opcode <= 0x47) { auto& value = reg[opcode - 0x40]; ++value; zero = value == 0; }
        else if (opcode >= 0x50 && opcode <= 0x57) push(reg[opcode - 0x50]);
        else if (opcode >= 0x58 && opcode <= 0x5f) reg[opcode - 0x58] = pop();
        else if (opcode == 0x68) push(fetchWord());
        else if (opcode == 0x6a) push(static_cast<uint16_t>(static_cast<int16_t>(static_cast<int8_t>(fetch()))));
        else if (opcode == 0xe8) { const auto offset = static_cast<int16_t>(fetchWord()); push(ip); ip = static_cast<uint16_t>(ip + offset); }
        else if (opcode == 0xc3) ip = pop();
        else if (opcode == 0x90 || opcode == 0xfa || opcode == 0xfb) { /* NOP, CLI, STI */ }
        else if (opcode == 0xf4) { if (display) display->waitUntilClosed(); return; }
        else if (opcode == 0xfc || opcode == 0xfd) direction = opcode == 0xfd;
        else if (opcode == 0xac) {
            const auto address = (static_cast<uint32_t>(ds) * 16 + reg[6]) & 0xfffff;
            setByteRegister(0, memory[address]);
            reg[6] = static_cast<uint16_t>(reg[6] + (direction ? -1 : 1));
        }
        else if (opcode == 0xa0 || opcode == 0xa2) {
            const auto offset = fetchWord();
            const auto address = (static_cast<uint32_t>(ds) * 16 + offset) & 0xfffff;
            if (opcode == 0xa0) setByteRegister(0, memory[address]);
            else memory[address] = static_cast<uint8_t>(reg[0]);
        }
        else if (opcode == 0x3c || opcode == 0xa8) {
            const auto operand = fetch();
            const auto al = static_cast<uint8_t>(reg[0]);
            if (opcode == 0x3c) { zero = al == operand; carry = al < operand; }
            else { zero = (al & operand) == 0; carry = false; }
        }
        else if (opcode == 0x3d) {
            const auto operand = fetchWord();
            zero = reg[0] == operand;
            carry = reg[0] < operand;
        }
        else if (opcode == 0x81) {
            const auto modrm = fetch();
            if ((modrm & 0xf8) != 0xf8) throw std::runtime_error("unsupported immediate arithmetic operation");
            const auto operand = fetchWord();
            zero = reg[modrm & 7] == operand;
            carry = reg[modrm & 7] < operand;
        }
        else if (opcode == 0x84) {
            const auto modrm = fetch();
            if ((modrm & 0xc0) != 0xc0) throw std::runtime_error("unsupported TEST addressing mode");
            const auto getByte = [this](unsigned index) {
                return static_cast<uint8_t>(reg[index & 3] >> (index < 4 ? 0 : 8));
            };
            zero = (getByte(modrm & 7) & getByte((modrm >> 3) & 7)) == 0;
            carry = false;
        }
        else if (opcode == 0x31) {
            const auto modrm = fetch();
            if ((modrm & 0xc0) != 0xc0) throw std::runtime_error("unsupported XOR addressing mode");
            auto& destination = reg[modrm & 7];
            destination ^= reg[(modrm >> 3) & 7];
            carry = false;
            zero = destination == 0;
        }
        else if (opcode == 0x8e) {
            const auto modrm = fetch();
            if ((modrm & 0xf8) == 0xc0) es = reg[modrm & 7];
            else if ((modrm & 0xf8) == 0xd8) ds = reg[modrm & 7];
            else if ((modrm & 0xf8) == 0xd0) ss = reg[modrm & 7];
            else throw std::runtime_error("unsupported segment register move");
        }
        else if (opcode == 0x72 || opcode == 0x73) {
            const auto offset = static_cast<int8_t>(fetch());
            if (carry == (opcode == 0x72)) ip = static_cast<uint16_t>(ip + offset);
        }
        else if (opcode == 0x74 || opcode == 0x75) {
            const auto offset = static_cast<int8_t>(fetch());
            if (zero == (opcode == 0x74)) ip = static_cast<uint16_t>(ip + offset);
        }
        else if (opcode == 0xea) {
            const auto target = fetchWord();
            cs = fetchWord();
            ip = target;
        }
        else if (opcode == 0xeb) { const auto offset = static_cast<int8_t>(fetch()); ip = static_cast<uint16_t>(ip + offset); }
        else if (opcode == 0xe9) { const auto offset = static_cast<int16_t>(fetchWord()); ip = static_cast<uint16_t>(ip + offset); }
        else if (opcode == 0xcd) {
            const auto interrupt = fetch();
            if (interrupt == 0x10 && reg[0] == 0x0013) {
                display.reset(new Display);
            } else if (interrupt == 0x10 && (reg[0] >> 8) == 0x0c && display) {
                display->setPixel(reg[1], reg[2], static_cast<uint8_t>(reg[0]));
            } else if (interrupt == 0x10 && (reg[0] >> 8) == 0x0e) {
#ifdef _WIN32
                if (!display) display.reset(new Display);
                display->putCharacter(static_cast<uint8_t>(reg[0]));
#else
                std::cout.put(static_cast<char>(reg[0] & 0xff));
                std::cout.flush();
#endif
            } else if (interrupt == 0x13 && (reg[0] >> 8) == 0x02) {
                // Fixed geometry: 16 heads, 63 sectors per track. CHS sectors start at 1.
                const unsigned count = reg[0] & 0xff;
                const unsigned sector = reg[1] & 0x3f;
                const unsigned cylinder = (reg[1] >> 8) | ((reg[1] & 0xc0) << 2);
                const unsigned head = reg[2] >> 8;
                const unsigned drive = reg[2] & 0xff;
                const size_t offset = ((cylinder * 16u + head) * 63u + (sector ? sector - 1u : 0u)) * 512u;
                const size_t length = count * 512u;
                const size_t destination = static_cast<size_t>(es) * 16u + reg[3];
                carry = drive != 0x80 || !count || !sector || head >= 16 || sector + count - 1 > 63 ||
                        offset > disk.size() || length > disk.size() - offset ||
                        static_cast<size_t>(reg[3]) + length > 0x10000 ||
                        destination > memory.size() || length > memory.size() - destination;
                if (carry) reg[0] = 0x0100;
                else {
                    std::copy_n(disk.begin() + offset, length, memory.begin() + destination);
                    reg[0] = static_cast<uint16_t>(count);
                }
            } else throw std::runtime_error("unsupported BIOS interrupt or function");
        } else {
            std::ostringstream message;
            message << "unsupported opcode 0x" << std::hex << static_cast<unsigned>(opcode) << " at " << cs << ':' << address;
            throw std::runtime_error(message.str());
        }
    }
    throw std::runtime_error("instruction limit exceeded");
}
}
