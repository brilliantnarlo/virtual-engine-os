#ifndef RAM_H
#define RAM_H

#include <cstdint>

namespace VirtualEngine {
    class Ram {

        private:
            uint8_t memory[256] = {};
            
        public:
            void write(uint32_t address, uint8_t value);
            uint8_t read(uint32_t address);
    };
}


#endif