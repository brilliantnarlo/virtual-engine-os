#include "../include/rom.h"



uint8_t VirtualEngine::Rom::read(uint32_t address) {
    return memory[address];
}