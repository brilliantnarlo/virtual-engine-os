#include "../include/program_counter.h"



void VirtualEngine::ProgramCounter::updatePC(VirtualEngine::Registers& cpu, bool reset, bool increment, bool jump, uint16_t jumpAddress) {
    if(reset) {
        cpu.PC = 0;
    }

    if(jump) {
        cpu.PC = jumpAddress;
    }

    else if(increment) {
        cpu.PC++;
    }
}