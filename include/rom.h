#ifndef ROM_H
#define ROM_H

#include <cstdint>

namespace VirtualEngine {
    class Rom {

        private:
            uint8_t memory[256] = {};
            
        public:
            uint8_t read(uint32_t address);
    };
}


#endif