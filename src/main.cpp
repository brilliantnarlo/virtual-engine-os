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
    VirtualEngine::Memory memory;
    

    // Write values into RAM
    memory.write(0x8000, 10);
    memory.write(0x8001, 20);

    // Read memory into CPU registers
    cpu.R[0] = memory.read(0x8000);
    cpu.R[1] = memory.read(0x8001);

    // Perform addition
    cpu.ACC = cpu.R[0] + cpu.R[1];

    // Store the result back into memory
    memory.write(0x8002, cpu.ACC);

    // Read an instruction byte from ROM
    cpu.IR = memory.read(cpu.PC);

    std::cout << "R0: " << (int)cpu.R[0] << "\n";
    std::cout << "R1: " << (int)cpu.R[1] << "\n";
    std::cout << "ACC: " << (int)cpu.ACC << "\n";
    std::cout << "IR: " << (int)cpu.IR << "\n";
    std::cout << "RAM: " << (int)memory.read(0x8002) << "\n";


    return 0;
}



int main(int argc, char** argv) {
    VirtualEngine::Main app;
    return app.main(argc, argv);
}