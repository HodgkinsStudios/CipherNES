.intel_syntax noprefix
.include "core/defs.inc"

.text
.global joypad_read
.global joypad_write

# ------------------------------------------------------------------------------
# uint8_t joypad_read(MiloGB *gb [rdi]) -> al
# Active-low DMG P1/JOYP register (0xFF00)
# ------------------------------------------------------------------------------
joypad_read:
    movzx   eax, byte ptr [rdi + GB_IO + IO_P1]
    and     eax, 0x30             # keep select bits P14/P15
    or      eax, 0xCF             # default high (unpressed + upper 2 bits 1)
    movzx   ecx, byte ptr [rdi + GB_JOYPAD_STATE]

    # If bit 4 is 0 (d-pad selected)
    test    eax, 0x10
    jnz     .check_buttons
    mov     edx, ecx
    shr     edx, 4                # Right=0, Left=1, Up=2, Down=3
    and     edx, 0x0F
    or      edx, 0xF0
    and     eax, edx

.check_buttons:
    # If bit 5 is 0 (action buttons selected)
    test    eax, 0x20
    jnz     .done
    mov     edx, ecx              # A=0, B=1, Sel=2, Start=3
    and     edx, 0x0F
    or      edx, 0xF0
    and     eax, edx

.done:
    ret

# ------------------------------------------------------------------------------
# void joypad_write(MiloGB *gb [rdi], uint16_t addr [si], uint8_t val [dl])
# ------------------------------------------------------------------------------
joypad_write:
    movzx   edx, dl
    and     edx, 0x30
    movzx   eax, byte ptr [rdi + GB_IO + IO_P1]
    and     eax, 0xCF
    or      eax, edx
    mov     [rdi + GB_IO + IO_P1], al
    ret
