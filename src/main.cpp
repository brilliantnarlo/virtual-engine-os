#include "pc.h"
#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: virtual-engine-os <boot-sector-or-disk-image>\n";
        return 1;
    }
    try {
        VirtualEngine::PC pc;
        pc.loadBootSector(argv[1]);
        pc.run();
    } catch (const std::exception& e) {
        std::cerr << "Emulation error: " << e.what() << '\n';
        return 1;
    }
}
