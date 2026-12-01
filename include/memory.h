#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <vector>

#include "ram.h"
#include "rom.h"

namespace VirtualEngine {
    class Memory {

        private:
            VirtualEngine::Ram ram;
            VirtualEngine::Rom rom;


        public:
            uint8_t read(uint16_t address);
            void write(uint16_t address, uint8_t data);

    };

}

#endif