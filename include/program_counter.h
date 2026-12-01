#ifndef PROGRAM_COUNTER_H
#define PROGRAM_COUNTER_H

#include "registers.h"

namespace VirtualEngine {
    class ProgramCounter {

        public:
            void updatePC(VirtualEngine::Registers& cpu, bool reset, bool increment, bool jump, uint16_t jumpAddress);

    };
}


#endif