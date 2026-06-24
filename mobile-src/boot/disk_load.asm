[bits 16]
disk_load:
    push dx

    mov ah, 0x02
    mov al, dh        ; number of sectors to read (save before clobbering)

    push dx           ; save dx (dh=sector count, dl=drive) again for compare later
    mov ch, 0x00       ; cylinder
    mov dh, 0x00       ; head — safe to clobber now, original saved on stack
    mov cl, 0x02       ; start sector

    int 0x13
    jc .disk_error

    pop dx            ; restore original dx (dh = expected sector count)
    cmp al, dh
    jne .sectors_error

    pop dx
    ret

.disk_error:
    mov bx, DISK_ERROR_MSG
    call print_string
    jmp $

.sectors_error:
    mov bx, SECTORS_ERROR_MSG
    call print_string
    jmp $

DISK_ERROR_MSG: db "Disk read error", 0
SECTORS_ERROR_MSG: db "Incorrect sectors read", 0
