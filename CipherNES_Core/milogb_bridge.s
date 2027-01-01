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
# Execute exactly one upstream CPU step and return its validated clock
# delta (bits 0..15), actual LY (16..23), and consumed VBlank (24).
# No new guest operation: both old reads and the event clear are folded
# into this call. The instance is exclusively owned by the kiosk thread.
.global ciphernes_milogb_step_observed
ciphernes_milogb_step_observed:
    test rdi,rdi
    jz 4f
    push rbx
    push r12
    sub rsp,8
    mov rbx,rdi
    mov r12,[rbx + GB_TOTAL_CYCLES]
    call milogb_step
    test eax,eax
    jz 5f
    mov rax,[rbx + GB_TOTAL_CYCLES]
    sub rax,r12
    jbe 5f
    cmp rax,256
    ja 5f
    movzx ecx,byte ptr [rbx + GB_IO + IO_LY]
    shl ecx,16
    or eax,ecx
    cmp byte ptr [rbx + GB_FRAME_READY],0
    je 6f
    mov byte ptr [rbx + GB_FRAME_READY],0
    or eax,0x01000000
6:  add rsp,8
    pop r12
    pop rbx
    ret
5:  xor eax,eax
    jmp 6b
4:  xor eax,eax
    ret
.section .note.GNU-stack,"",@progbits
