#ifndef RAM_H
#define RAM_H

#include <cstdint>

namespace VirtualEngine {
    class Ram {

        private:
            uint16_t ram[32768] = {};
            
        public:
            void write(uint16_t address, uint8_t value);
            uint8_t read(uint16_t address);
    };
}


#endif