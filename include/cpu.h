#ifndef CPU_H
#define CPU_H

#include <cstdint>
#include "main.h"

namespace VirtualEngine {
    class CPU {

        private:
            VirtualEngine::Memory memory;
            VirtualEngine::Registers registers;

        public:
            void reset();
            uint8_t fetchByte(VirtualEngine::Registers& cpu, VirtualEngine::Memory& memory);
            void fetchInstruction();
            void jump(uint16_t address);


            
    };
}

#endif