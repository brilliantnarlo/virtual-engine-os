#ifndef MAIN_H
#define MAIN_H

#include "memory.h"
#include "registers.h"
#include "ram.h"
#include "rom.h"

namespace VirtualEngine {

    class Main {
        public:
            int main(int argc, char** argv);
    };
}


#endif