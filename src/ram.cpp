#include "../include/ram.h"



void VirtualEngine::Ram::write(uint32_t address, uint8_t value) {
    memory[address] = value;
}

uint8_t VirtualEngine::Ram::read(uint32_t address) {
    return memory[address];
}