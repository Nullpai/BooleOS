[BITS 16]

global _set_gfx_mode
global _set_text_mode
global _wait_key
global _put_pixel
global _set_palette

segment _TEXT class=CODE

_set_gfx_mode:
    mov ax, 0x0013
    int 0x10
    ret

_set_text_mode:
    mov ax, 0x0003
    int 0x10
    ret

_wait_key:
    xor ah, ah
    int 0x16
    xor ah, ah
    ret

_put_pixel:
    push bp
    mov bp, sp
    push es
    push di

    mov ax, 0xA000
    mov es, ax

    mov ax, [bp+6]
    mov di, 320
    mul di
    add ax, [bp+4]
    mov di, ax

    mov al, [bp+8]
    mov [es:di], al

    pop di
    pop es
    pop bp
    ret

_set_palette:
    push bp
    mov bp, sp

    mov dx, 0x3C8
    mov al, [bp+4]
    out dx, al

    mov dx, 0x3C9
    mov al, [bp+6]
    out dx, al
    mov al, [bp+8]
    out dx, al
    mov al, [bp+10]
    out dx, al

    pop bp
    ret
