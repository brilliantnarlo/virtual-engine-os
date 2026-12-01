#include "../include/memory.h"


VirtualEngine::Memory::Memory(std::size_t size) : ram(size, 0) {}

uint8_t VirtualEngine::Memory::read(uint32_t address) {
    return ram.at(address);
}

void VirtualEngine::Memory::write(uint32_t address, uint8_t value) {
    ram.at(address) = value;
}

std::size_t VirtualEngine::Memory::get_size() {
    return ram.size();
}