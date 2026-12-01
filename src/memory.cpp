#include "../include/memory.h"



uint8_t VirtualEngine::Memory::read(uint16_t address) {

    if (address < 0x8000) {
        return rom.read(address);
    }

    return ram.read(address - 0x8000);
}


void VirtualEngine::Memory::write(uint16_t address, uint8_t value) {
    if (address >= 0x8000) {
        ram.write(address - 0x8000, value);
    }
}

