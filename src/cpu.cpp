#include "../include/cpu.h"


void VirtualEngine::CPU::reset() {
    registers = Registers{};
}


uint8_t VirtualEngine::CPU::fetchByte(VirtualEngine::Registers& cpu, VirtualEngine::Memory& memory) {
    uint8_t data = memory.read(cpu.PC);
    cpu.PC++;
    return data;
}

void VirtualEngine::CPU::fetchInstruction() {
    registers.PC = fetchByte();
}


void VirtualEngine::CPU::jump(uint16_t address) {
    registers.PC = address;
}