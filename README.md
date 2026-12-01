# virtual-engine-os

### 1: Memory Emulation

- Read
- Write
- Get Size


### 2: Registers
What is a CPU register?
A register is a small storage location inside a CPU that temporarily holds binary data.

For our custom 8-bit CPU, let's define the following registers:
Register	Name	Size	Purpose
R0	General-purpose register	8 bits	Store data
R1	General-purpose register	8 bits	Store data
R2	General-purpose register	8 bits	Store data
R3	General-purpose register	8 bits	Store data
ACC	Accumulator	8 bits	Store arithmetic results
PC	Program Counter	16 bits	Address of the next instruction
IR	Instruction Register	8 bits	Store the current instruction
FLAGS	Status Register	8 bits	Store CPU status

Emulating register overflow
An 8-bit unsigned register can only store values between 0 and 255.

```cpp
cpu.R0 = 255;

cpu.R0 = cpu.R0 + 1;

std::cout << (int)cpu.R0;
```

Output:
```bash
0
```


### Steps

Write to RAM memory
Read from RAM to CPU Registers
Perform CPU instruction
Write the result back into RAM memory