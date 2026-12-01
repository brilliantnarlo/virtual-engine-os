; nasm -f bin examples/message-boot.asm -o message-boot.img
bits 16
org 0x7c00
    xor ax, ax
    mov ds, ax
    cld
    mov al, 'M'
    mov [message], al
    mov al, [message]
    cmp al, 'M'
    jne failure
    mov si, message
next_character:
    lodsb
    test al, al
    jz done
    mov ah, 0x0e
    int 0x10
    jmp next_character
done:
    hlt
failure:
    mov ah, 0x0e
    mov al, 'E'
    int 0x10
    hlt
message: db '?emory works!', 0
times 510 - ($ - $$) db 0
dw 0xaa55
