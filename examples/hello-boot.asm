; nasm -f bin examples/hello-boot.asm -o hello-boot.img
bits 16
org 0x7c00
mov ah, 0x0e
mov al, 'H'
int 0x10
mov al, 'i'
int 0x10
mov al, '!'
int 0x10
hlt
times 510 - ($ - $$) db 0
dw 0xaa55
