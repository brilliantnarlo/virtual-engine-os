#include "../include/rom.h"



uint8_t VirtualEngine::Rom::read(uint16_t address) {
    return rom[address];
}