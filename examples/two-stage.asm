; nasm -f bin examples/two-stage.asm -o two-stage.img
bits 16
org 0x7c00
    xor ax, ax
    mov es, ax
    mov bx, 0x7e00
    mov ah, 0x02
    mov al, 1
    mov ch, 0
    mov cl, 2
    mov dh, 0
    mov dl, 0x80
    int 0x13
    jc disk_error
    jmp 0:0x7e00
disk_error:
    mov ah, 0x0e
    mov al, 'E'
    int 0x10
    hlt
times 510 - ($ - $$) db 0
dw 0xaa55
stage2:
    mov ah, 0x0e
    mov al, 'O'
    int 0x10
    mov al, 'K'
    int 0x10
    hlt
times 1024 - ($ - $$) db 0
