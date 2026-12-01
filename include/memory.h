#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <vector>

namespace VirtualEngine {
    class Memory {

        private:
            std::vector<uint8_t> ram;

        public:
            explicit Memory(std::size_t size);

            uint8_t read(uint32_t address);
            void write(uint32_t address, uint8_t value);
            std::size_t get_size();

    };

}

#endif