# virtual-engine-os

## x86 boot-sector prototype

Build with `make`, then run `make run ARGS=path/to/disk.img`. The image must
contain a 512-byte boot sector ending in `55 AA`. For a small example, run
`nasm -f bin examples/hello-boot.asm -o hello-boot.img` and pass that image.

This is an early real-mode interpreter, not yet an x86-64 PC or an OS-capable
emulator. It loads the first sector at 0000:7C00, sets DL to 80h, and supports
immediate register moves, relative jumps, NOP, CLI, STI, HLT, and BIOS INT 10h
teletype output (AH=0Eh). CLI and STI do not yet affect interrupts; HLT ends
execution. Unsupported operations produce an error. There is no BIOS firmware,
protected/long mode, device emulation, or hardware interrupt support.
The 8-bit architecture notes below describe the earlier prototype.

The prototype also supports BIOS INT 13h function 02h sector reads from drive
80h, using fixed geometry of 16 heads and 63 sectors per track. Reads set the
carry flag and AH on failure. To try a boot sector that loads a second stage:

```
nasm -f bin examples/two-stage.asm -o two-stage.img
make run ARGS=two-stage.img
```

This prints `OK`. Disk writes, other BIOS functions, and full CPU flags and
addressing modes remain unimplemented.

`examples/message-boot.asm` demonstrates loading a zero-terminated string
from memory using DS:SI, LODSB, TEST and a conditional branch. Assemble it
with NASM as above and run the resulting image; it prints `Memory works!`.
The emulator supports byte accumulator direct memory loads/stores, but not
general ModR/M memory addressing. Only carry, zero and direction flags are
currently tracked, and only for the supported instructions.

The CPU also supports SS, register and immediate PUSH, register POP, near CALL
and RET, and CMP AX with an immediate. `examples/stack-boot.asm` exercises a
stack and subroutine; it prints `S` if successful.

On Windows, BIOS teletype output appears in the emulator window (40 columns by
25 rows). The window remains open after HLT until closed. Text wraps and scrolls;
carriage return, line feed, and backspace are supported. On other platforms,
teletype output remains in the terminal.

On Windows, a guest can open a 320x200 graphics window using BIOS INT 10h
mode 13h and draw pixels using function 0Ch. Assemble and run
`examples/graphics-boot.asm` to display a red rectangle; close the window to
exit after the guest halts. This is a minimal BIOS pixel interface with a
fixed RGB332 palette, not VGA hardware or a full QEMU-compatible display.
Direct video memory access, keyboard input, and other graphics modes are not
implemented. Graphics mode currently requires Windows.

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
Read an instruction byte from ROM

Instruction Set Architecture (ISA)
An Instruction Set Architecture defines what a CPU does when it reads a particular instruction.
