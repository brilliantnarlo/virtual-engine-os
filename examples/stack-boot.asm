bits 16
org 0x7c00
    xor ax, ax
    mov ss, ax
    mov sp, 0x7000
    mov ax, 0x1234
    push ax
    mov ax, 0
    pop ax
    push ax
    call print
    pop ax
    cmp ax, 0x1234
    jne failure
    hlt
print:
    mov ah, 0x0e
    mov al, 'S'
    int 0x10
    ret
failure:
    mov ah, 0x0e
    mov al, 'E'
    int 0x10
    hlt
times 510 - ($ - $$) db 0
dw 0xaa55
