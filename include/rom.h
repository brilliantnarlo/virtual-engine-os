#ifndef ROM_H
#define ROM_H

#include <cstdint>

namespace VirtualEngine {
    class Rom {

        private:
            uint8_t rom[32768] = {
                0x01, 0x0A,
                0x02, 0x14,
                0x03, 0xFF
            };
            
        public:
            uint8_t read(uint16_t address);
    };
}


#endif