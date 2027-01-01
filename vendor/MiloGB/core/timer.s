.intel_syntax noprefix
.include "core/defs.inc"

.text
.global timer_step
.global timer_write_div
.global timer_write_tac
.global timer_write_tima
.global timer_write_tma

# ------------------------------------------------------------------------------
# Helper: compute current falling-edge mux output bit (0 or 1) in al
# Clobbers: rax, rcx, rdx
# ------------------------------------------------------------------------------
timer_mux_bit:
    movzx   ecx, byte ptr [rdi + GB_IO + IO_TAC]
    test    ecx, 0x04
    jz      .mux_zero
    and     ecx, 0x03
    movzx   eax, word ptr [rdi + GB_SYS_COUNTER]
    # TAC 00 -> bit 9, 01 -> bit 3, 10 -> bit 5, 11 -> bit 7
    cmp     ecx, 0
    je      .bit9
    cmp     ecx, 1
    je      .bit3
    cmp     ecx, 2
    je      .bit5
    shr     eax, 7
    and     eax, 1
    ret
.bit9:
    shr     eax, 9
    and     eax, 1
    ret
.bit3:
    shr     eax, 3
    and     eax, 1
    ret
.bit5:
    shr     eax, 5
    and     eax, 1
    ret
.mux_zero:
    xor     eax, eax
    ret

# ------------------------------------------------------------------------------
# Helper: increment TIMA (triggers overflow -> 4-T-cycle TMA reload delay)
# Clobbers: r8d
# ------------------------------------------------------------------------------
timer_inc_tima:
    movzx   r8d, byte ptr [rdi + GB_IO + IO_TIMA]
    inc     r8d
    cmp     r8d, 0x100
    jb      .inc_ok
    mov     byte ptr [rdi + GB_IO + IO_TIMA], 0x00
    mov     byte ptr [rdi + GB_TIMA_OVF_CNT], 4
    ret
.inc_ok:
    mov     [rdi + GB_IO + IO_TIMA], r8b
    ret

# ------------------------------------------------------------------------------
# Helper: check falling edge (prev=1 && curr=0) and update prev_bit
# Clobbers: rax, rcx, rdx, r8
# ------------------------------------------------------------------------------
timer_check_edge:
    call    timer_mux_bit
    movzx   ecx, byte ptr [rdi + GB_TIMER_PREV_BIT]
    mov     [rdi + GB_TIMER_PREV_BIT], al
    test    ecx, ecx
    jz      .edge_none
    test    eax, eax
    jnz     .edge_none
    call    timer_inc_tima
.edge_none:
    ret

# ------------------------------------------------------------------------------
# void timer_step(MiloGB *gb [rdi], uint32_t t_cycles [esi])
# Advances 16-bit internal DMG DIV counter in 4-T-cycle M-cycle ticks.
# Exact falling-edge TIMA increment + Cycle-A (4T) overflow delay + Cycle-B (4T) reload.
# ------------------------------------------------------------------------------
timer_step:
    push    rbx
    mov     ebx, esi
.m_loop:
    cmp     ebx, 4
    jb      .m_done
    sub     ebx, 4

    # Advance Cycle-B reload flag (clears after 4 T-cycles)
    cmp     byte ptr [rdi + GB_TIMA_RELOAD_B], 0
    je      .check_ovf
    mov     byte ptr [rdi + GB_TIMA_RELOAD_B], 0

.check_ovf:
    # Advance Cycle-A overflow delay (4 T-cycles after 0xFF->0x00)
    movzx   eax, byte ptr [rdi + GB_TIMA_OVF_CNT]
    test    eax, eax
    jz      .advance_sys
    sub     eax, 4
    mov     [rdi + GB_TIMA_OVF_CNT], al
    jnz     .advance_sys
    # Reload TMA -> TIMA and raise INT_TIMER
    movzx   eax, byte ptr [rdi + GB_IO + IO_TMA]
    mov     [rdi + GB_IO + IO_TIMA], al
    or      byte ptr [rdi + GB_IO + IO_IF], INT_TIMER
    mov     byte ptr [rdi + GB_TIMA_RELOAD_B], 1

.advance_sys:
    movzx   eax, word ptr [rdi + GB_SYS_COUNTER]
    add     eax, 4
    and     eax, 0xFFFF
    mov     [rdi + GB_SYS_COUNTER], ax
    mov     [rdi + GB_IO + IO_DIV], ah
    call    timer_check_edge
    # DMG DIV-APU: falling edge of SYS_COUNTER bit 12 (512 Hz frame sequencer)
    movzx   eax, word ptr [rdi + GB_SYS_COUNTER]
    shr     eax, 12
    and     eax, 1
    movzx   ecx, byte ptr [rdi + GB_APU_FS_PREV]
    mov     [rdi + GB_APU_FS_PREV], al
    test    ecx, ecx
    jz      .no_div_apu
    test    eax, eax
    jnz     .no_div_apu
    call    apu_clock_fs
.no_div_apu:
    # DMG internal serial clock: falling edge of SYS_COUNTER bit 8 (512T/bit)
    movzx   eax, word ptr [rdi + GB_SYS_COUNTER]
    shr     eax, 8
    and     eax, 1
    movzx   ecx, byte ptr [rdi + GB_SERIAL_PREV]
    mov     [rdi + GB_SERIAL_PREV], al
    test    ecx, ecx
    jz      .m_loop
    test    eax, eax
    jnz     .m_loop
    movzx   edx, byte ptr [rdi + GB_SERIAL_BITS]
    test    edx, edx
    jz      .m_loop
    movzx   eax, byte ptr [rdi + GB_IO + IO_SB]
    shl     eax, 1
    or      eax, 1
    mov     [rdi + GB_IO + IO_SB], al
    dec     edx
    mov     [rdi + GB_SERIAL_BITS], dl
    jnz     .m_loop
    and     byte ptr [rdi + GB_IO + IO_SC], 0x7F
    or      byte ptr [rdi + GB_IO + IO_IF], INT_SERIAL
    jmp     .m_loop

.m_done:
    pop     rbx
    ret

# ------------------------------------------------------------------------------
# I/O write handlers (called from mmu_write8, rdi = gb, dl = val)
# ------------------------------------------------------------------------------
timer_write_div:
    movzx   eax, word ptr [rdi + GB_SYS_COUNTER]
    mov     word ptr [rdi + GB_SYS_COUNTER], 0
    mov     byte ptr [rdi + GB_IO + IO_DIV], 0
    mov     word ptr [rdi + GB_DIV_COUNTER], 0
    # Check DIV-APU falling edge (bit 12: 1 -> 0)
    mov     byte ptr [rdi + GB_APU_FS_PREV], 0
    test    eax, 0x1000
    jz      1f
    call    apu_clock_fs
1:  call    timer_check_edge
    ret

timer_write_tac:
    or      dl, 0xF8
    mov     [rdi + GB_IO + IO_TAC], dl
    call    timer_check_edge
    ret

timer_write_tima:
    # Writing TIMA during Cycle-B reload is ignored on DMG
    cmp     byte ptr [rdi + GB_TIMA_RELOAD_B], 0
    jne     .wt_ignored
    # Writing TIMA during Cycle-A overflow delay cancels the pending reload & IRQ
    mov     byte ptr [rdi + GB_TIMA_OVF_CNT], 0
    mov     [rdi + GB_IO + IO_TIMA], dl
.wt_ignored:
    ret

timer_write_tma:
    mov     [rdi + GB_IO + IO_TMA], dl
    # Writing TMA during Cycle-B reload also updates TIMA to the new TMA value
    cmp     byte ptr [rdi + GB_TIMA_RELOAD_B], 0
    je      .wtma_done
    mov     [rdi + GB_IO + IO_TIMA], dl
.wtma_done:
    ret
