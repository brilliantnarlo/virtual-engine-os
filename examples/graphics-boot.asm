; nasm -f bin examples/graphics-boot.asm -o graphics-boot.img
bits 16
org 0x7c00
    mov ax, 0x0013
    int 0x10
    mov ah, 0x0c
    mov al, 0xe0
    mov dx, 50
row:
    mov cx, 60
pixel:
    int 0x10
    inc cx
    cmp cx, 260
    jne pixel
    inc dx
    cmp dx, 150
    jne row
    hlt
times 510 - ($ - $$) db 0
dw 0xaa55
