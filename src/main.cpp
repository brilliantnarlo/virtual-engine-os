#include <iostream>

#include "../include/main.h"




int VirtualEngine::Main::main(int argc, char** argv) {

    // VirtualEngine::Memory memory(1024 * 1024); // 1MB

    // memory.write(0x0000, 0x01);
    // memory.write(0x0001, 0x05);
    // memory.write(0x0002, 0xFF);

    // std::cout << "Memory: " << memory.get_size() << std::endl;
    // std::cout << "Address 0x0000: "
    //           << static_cast<int>(
    //                  memory.read(0x0002)
    //              )
    //           << '\n';

    VirtualEngine::Registers cpu;
    cpu.R[0] = 5;
    cpu.R[1] = 5;

    cpu.ACC = cpu.R[0] + cpu.R[1];

    std::cout << "R0: " << (int)cpu.R[0] << "\n";
    std::cout << "R1: " << (int)cpu.R[1] << "\n";
    std::cout << "ACC: " << (int)cpu.ACC << "\n";



    return 0;
}



int main(int argc, char** argv) {
    VirtualEngine::Main app;
    return app.main(argc, argv);
}