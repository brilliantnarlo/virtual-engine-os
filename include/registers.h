#ifndef REGISTERS_H
#define REGISTERS_H

#include <cstdint>

namespace VirtualEngine {
    struct Registers {

        uint8_t R[4] = {};

        // uint8_t R0 = 0;
        // uint8_t R1 = 0;
        // uint8_t R2 = 0;
        // uint8_t R3 = 0;

        uint8_t ACC = 0;

        uint16_t PC = 0;

        uint8_t IR = 0;
        uint8_t FLAGS = 0;

    };

    void reset(Registers& cpu);

}
#endif