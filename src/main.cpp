#include <iostream>

#include "../include/main.h"



int VirtualEngine::Main::main(int argc, char** argv) {

    VirtualEngine::Memory memory(64 * 1024);

    std::cout << "Memory: " << memory.get_size() << std::endl;


    return 0;
}



int main(int argc, char** argv) {
    VirtualEngine::Main app;
    return app.main(argc, argv);
}