; PerfectDarkOS bootloader (BIOS, LBA, VGA mode 13h)
; Loads kernel from LBA 1 into 0x0000:0x1000, switches to protected mode

BITS 16
ORG 0x7C00

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti

    mov [boot_drive], dl

    ; Set VGA mode 13h (320x200x256)
    mov ax, 0x0013
    int 0x10

    ; Load kernel using INT 13h extensions (LBA)
    mov si, dap
    mov dl, [boot_drive]
    mov ah, 0x42
    int 0x13
    jc disk_error

    ; Enable A20 (fast A20 gate)
    in al, 0x92
    or al, 0x02
    out 0x92, al

    cli
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 0x1
    mov cr0, eax
    jmp 0x08:pm_entry

disk_error:
    hlt
    jmp disk_error

; ----- Protected mode entry -----
BITS 32
pm_entry:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov fs, ax
    mov gs, ax

    ; Jump to kernel entry at 0x1000
    jmp 0x08:0x1000

; ----- GDT -----
ALIGN 8
GDT:
    dq 0x0000000000000000
    dq 0x00CF9A000000FFFF ; code
    dq 0x00CF92000000FFFF ; data

GDT_end:

gdt_descriptor:
    dw GDT_end - GDT - 1
    dd GDT

; ----- Disk Address Packet -----
ALIGN 4
; Reads SECTORS_TO_LOAD sectors from LBA 1 into 0x0000:0x1000
SECTORS_TO_LOAD equ 64

dap:
    db 0x10       ; size
    db 0x00       ; reserved
    dw SECTORS_TO_LOAD
    dw 0x1000     ; offset
    dw 0x0000     ; segment
    dq 0x0000000000000001 ; LBA = 1

boot_drive: db 0

TIMES 510-($-$$) db 0
DW 0xAA55
