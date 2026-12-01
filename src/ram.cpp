#include "../include/ram.h"



void VirtualEngine::Ram::write(uint16_t address, uint8_t value) {
    ram[address] = value;
}

uint8_t VirtualEngine::Ram::read(uint16_t address) {
    return ram[address];
}