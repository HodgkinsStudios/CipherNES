.intel_syntax noprefix
.include "core/defs.inc"
.text
# Integration-only versioned accessors; upstream ASM source remains unchanged.
.global ciphernes_milogb_take_vblank
ciphernes_milogb_take_vblank:
    xor eax, eax
    test rdi, rdi
    jz 1f
    xchg al, byte ptr [rdi + GB_FRAME_READY]
1:  ret
.global ciphernes_milogb_export_eram
ciphernes_milogb_export_eram:
    test rdi,rdi
    jz 2f
    test rsi,rsi
    jz 2f
    cmp edx, 0x8000
    jne 2f
    lea rax, [rdi + GB_ERAM]
    mov rdi, rsi
    mov rsi, rax
    mov ecx, 0x1000
    rep movsq
    xor eax,eax
    ret
2:  mov eax,-1
    ret
.global ciphernes_milogb_import_eram
ciphernes_milogb_import_eram:
    test rdi,rdi
    jz 3f
    test rsi,rsi
    jz 3f
    cmp edx, 0x8000
    jne 3f
    add rdi, GB_ERAM
    mov ecx, 0x1000
    rep movsq
    xor eax,eax
    ret
3:  mov eax,-1
    ret
.section .note.GNU-stack,"",@progbits
