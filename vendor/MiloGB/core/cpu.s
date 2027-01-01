.intel_syntax noprefix
.include "core/defs.inc"

.section .rodata
# Maps 3-bit DMG register index (0=B,1=C,2=D,3=E,4=H,5=L,6=(HL),7=A) to state offset
reg_offset_tbl:
    .byte GB_B, GB_C, GB_D, GB_E, GB_H, GB_L, 0xFF, GB_A

.text
.global cpu_reset
.global cpu_step

# ------------------------------------------------------------------------------
# void cpu_reset(MiloGB *gb [rdi])
# Initializes Sharp LR35902 registers to post-boot-ROM DMG values.
# ------------------------------------------------------------------------------
cpu_reset:
    mov     byte ptr [rdi + GB_A], 0x01
    mov     byte ptr [rdi + GB_F], 0xB0
    mov     byte ptr [rdi + GB_B], 0x00
    mov     byte ptr [rdi + GB_C], 0x13
    mov     byte ptr [rdi + GB_D], 0x00
    mov     byte ptr [rdi + GB_E], 0xD8
    mov     byte ptr [rdi + GB_H], 0x01
    mov     byte ptr [rdi + GB_L], 0x4D
    mov     word ptr [rdi + GB_SP], 0xFFFE
    mov     word ptr [rdi + GB_PC], 0x0100
    mov     byte ptr [rdi + GB_IME], 0
    mov     byte ptr [rdi + GB_HALTED], 0
    mov     byte ptr [rdi + GB_STOPPED], 0
    mov     byte ptr [rdi + GB_IME_DELAY], 0
    mov     byte ptr [rdi + GB_HALT_BUG], 0
    mov     qword ptr [rdi + GB_TOTAL_CYCLES], 0
    mov     qword ptr [rdi + GB_UNIMPL_COUNT], 0
    mov     byte ptr [rdi + GB_LAST_OPCODE], 0
    mov     byte ptr [rdi + GB_CPU_DOT], 0
    ret

# ------------------------------------------------------------------------------
# Low-level helpers (all preserve rdi, rbx, r12-r15)
# ------------------------------------------------------------------------------
fetch8:
    movzx   esi, word ptr [rdi + GB_PC]
    cmp     byte ptr [rdi + GB_HALT_BUG], 0
    je      1f
    mov     byte ptr [rdi + GB_HALT_BUG], 0
    jmp     2f
1:
    lea     eax, [esi + 1]
    mov     [rdi + GB_PC], ax
2:
    call    cycle_read
    ret

fetch16:
    push    r12
    call    fetch8
    movzx   r12d, al
    call    fetch8
    shl     eax, 8
    or      eax, r12d
    pop     r12
    ret

# tick_to_t(gb [rdi], target_t [esi]) - advances only remaining T-cycles to target_t
tick_to_t:
    cmp     r14d, esi
    jae     1f
    sub     esi, r14d
    jmp     tick_n
1:  ret

# cycle_idle(gb [rdi]) - 1 idle M-cycle (4T)
cycle_idle:
    mov     esi, 4
    jmp     tick_n

# cycle_read(gb [rdi], addr [esi]) -> al - uniform M-cycle read at T2
cycle_read:
    push    rsi
    mov     esi, 3
    call    tick_n
    pop     rsi
    call    mmu_read8
    push    rax
    mov     esi, 1
    call    tick_n
    pop     rax
    ret

# cycle_write(gb [rdi], addr [esi], val [dl]) - uniform M-cycle write at T2
cycle_write:
    push    rsi
    push    rdx
    mov     esi, 3
    call    tick_n
    pop     rdx
    pop     rsi
    call    mmu_write8
    mov     esi, 1
    call    tick_n
    ret

# tick_n(gb [rdi], t_cycles [esi]) - per-T-cycle bus/PPU/APU stepper
# Preserves rbx, r12, r13, r14, rdi
tick_n:
    add     r14d, esi
    push    rbx
    mov     ebx, esi
.tn_loop:
    test    ebx, ebx
    jz      .tn_done
    dec     ebx
    add     qword ptr [rdi + GB_TOTAL_CYCLES], 1
    mov     esi, 1
    call    ppu_step
    mov     esi, 1
    call    apu_step
    movzx   eax, byte ptr [rdi + GB_CPU_DOT]
    inc     eax
    cmp     eax, 4
    jb      .tn_store_dot
    xor     eax, eax
    mov     [rdi + GB_CPU_DOT], al
    mov     esi, 4
    call    timer_step
    mov     esi, 4
    call    dma_step
    jmp     .tn_loop
.tn_store_dot:
    mov     [rdi + GB_CPU_DOT], al
    jmp     .tn_loop
.tn_done:
    pop     rbx
    ret

# DMG push16: writes high byte to SP-1 FIRST, then low byte to SP-2.
# (Does not tick; callers that need M-cycle accuracy call push16_m.)
push16:
    push    rbx
    movzx   ebx, si
    movzx   eax, word ptr [rdi + GB_SP]
    dec     eax
    mov     [rdi + GB_SP], ax
    mov     esi, eax
    mov     edx, ebx
    shr     edx, 8
    call    mmu_write8
    movzx   eax, word ptr [rdi + GB_SP]
    dec     eax
    mov     [rdi + GB_SP], ax
    mov     esi, eax
    mov     edx, ebx
    call    mmu_write8
    pop     rbx
    ret

# M-cycle accurate push16: M-hi (4T) then M-lo (4T)
push16_m:
    push    rbx
    movzx   ebx, si
    movzx   eax, word ptr [rdi + GB_SP]
    dec     eax
    mov     [rdi + GB_SP], ax
    mov     esi, eax
    mov     edx, ebx
    shr     edx, 8
    call    cycle_write
    movzx   eax, word ptr [rdi + GB_SP]
    dec     eax
    mov     [rdi + GB_SP], ax
    mov     esi, eax
    mov     edx, ebx
    call    cycle_write
    pop     rbx
    ret

pop16:
    movzx   esi, word ptr [rdi + GB_SP]
    lea     eax, [esi + 2]
    mov     [rdi + GB_SP], ax
    call    mmu_read16
    ret

# M-cycle accurate pop16: M-lo (4T), M-hi (4T)
pop16_m:
    push    rbx
    movzx   esi, word ptr [rdi + GB_SP]
    push    rsi
    and     esi, 0xFF00
    cmp     esi, 0xFE00
    jne     9f
    call    ppu_oam_corrupt_read_incdec
9:  pop     rsi
    lea     eax, [esi + 1]
    mov     [rdi + GB_SP], ax
    call    cycle_read
    movzx   ebx, al
    movzx   esi, word ptr [rdi + GB_SP]
    lea     eax, [esi + 1]
    mov     [rdi + GB_SP], ax
    call    cycle_read
    shl     eax, 8
    or      ebx, eax
    mov     eax, ebx
    pop     rbx
    ret

read_r8:
    # esi = 0..7 -> al
    cmp     esi, 6
    je      1f
    lea     rax, [rip + reg_offset_tbl]
    movzx   eax, byte ptr [rax + rsi]
    movzx   eax, byte ptr [rdi + rax]
    ret
1:
    movzx   esi, byte ptr [rdi + GB_H]
    shl     esi, 8
    or      sil, byte ptr [rdi + GB_L]
    call    cycle_read
    ret

write_r8:
    # esi = 0..7, dl = val
    cmp     esi, 6
    je      1f
    lea     rax, [rip + reg_offset_tbl]
    movzx   eax, byte ptr [rax + rsi]
    mov     [rdi + rax], dl
    ret
1:
    movzx   esi, byte ptr [rdi + GB_H]
    shl     esi, 8
    or      sil, byte ptr [rdi + GB_L]
    call    cycle_write
    ret

read_rr:
    # ecx = 0(BC),1(DE),2(HL),3(SP) -> ax
    cmp     ecx, 0
    je      1f
    cmp     ecx, 1
    je      2f
    cmp     ecx, 2
    je      3f
    movzx   eax, word ptr [rdi + GB_SP]
    ret
1:
    movzx   eax, byte ptr [rdi + GB_B]
    shl     eax, 8
    or      al, byte ptr [rdi + GB_C]
    ret
2:
    movzx   eax, byte ptr [rdi + GB_D]
    shl     eax, 8
    or      al, byte ptr [rdi + GB_E]
    ret
3:
    movzx   eax, byte ptr [rdi + GB_H]
    shl     eax, 8
    or      al, byte ptr [rdi + GB_L]
    ret

write_rr:
    # ecx = 0(BC),1(DE),2(HL),3(SP), dx = val
    cmp     ecx, 0
    je      1f
    cmp     ecx, 1
    je      2f
    cmp     ecx, 2
    je      3f
    mov     [rdi + GB_SP], dx
    ret
1:
    mov     [rdi + GB_C], dl
    mov     [rdi + GB_B], dh
    ret
2:
    mov     [rdi + GB_E], dl
    mov     [rdi + GB_D], dh
    ret
3:
    mov     [rdi + GB_L], dl
    mov     [rdi + GB_H], dh
    ret

test_cond:
    # ecx = 0(NZ),1(Z),2(NC),3(C) -> eax = 1 if true
    movzx   edx, byte ptr [rdi + GB_F]
    cmp     ecx, 0
    je      .c_nz
    cmp     ecx, 1
    je      .c_z
    cmp     ecx, 2
    je      .c_nc
    test    edx, FLAG_C
    setnz   al
    movzx   eax, al
    ret
.c_nz:
    test    edx, FLAG_Z
    setz    al
    movzx   eax, al
    ret
.c_z:
    test    edx, FLAG_Z
    setnz   al
    movzx   eax, al
    ret
.c_nc:
    test    edx, FLAG_C
    setz    al
    movzx   eax, al
    ret

# ------------------------------------------------------------------------------
# Unified ALU 8-bit op against A: ecx = op (0..7), dl = operand
#   0=ADD, 1=ADC, 2=SUB, 3=SBC, 4=AND, 5=XOR, 6=OR, 7=CP
# ------------------------------------------------------------------------------
alu_a_op:
    movzx   eax, byte ptr [rdi + GB_A]
    movzx   esi, dl
    cmp     ecx, 0
    je      .alu_add
    cmp     ecx, 1
    je      .alu_adc
    cmp     ecx, 2
    je      .alu_sub
    cmp     ecx, 3
    je      .alu_sbc
    cmp     ecx, 4
    je      .alu_and
    cmp     ecx, 5
    je      .alu_xor
    cmp     ecx, 6
    je      .alu_or
    jmp     .alu_cp

.alu_add:
    xor     r9d, r9d
    jmp     .alu_add_common
.alu_adc:
    movzx   r9d, byte ptr [rdi + GB_F]
    shr     r9d, 4
    and     r9d, 1
.alu_add_common:
    mov     r8d, eax
    add     eax, esi
    add     eax, r9d
    xor     edx, edx
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    cmp     eax, 0x100
    jb      2f
    or      edx, FLAG_C
2:
    and     r8d, 0x0F
    and     esi, 0x0F
    add     r8d, esi
    add     r8d, r9d
    cmp     r8d, 0x10
    jb      3f
    or      edx, FLAG_H
3:
    mov     [rdi + GB_A], al
    mov     [rdi + GB_F], dl
    ret

.alu_sub:
    xor     r9d, r9d
    jmp     .alu_sub_common
.alu_sbc:
    movzx   r9d, byte ptr [rdi + GB_F]
    shr     r9d, 4
    and     r9d, 1
.alu_sub_common:
    mov     r8d, eax
    sub     eax, esi
    sub     eax, r9d
    mov     edx, FLAG_N
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    test    eax, eax
    jns     2f
    or      edx, FLAG_C
2:
    and     r8d, 0x0F
    and     esi, 0x0F
    sub     r8d, esi
    sub     r8d, r9d
    jns     3f
    or      edx, FLAG_H
3:
    mov     [rdi + GB_A], al
    mov     [rdi + GB_F], dl
    ret

.alu_and:
    and     al, sil
    mov     [rdi + GB_A], al
    mov     dl, FLAG_H
    test    al, al
    jnz     1f
    or      dl, FLAG_Z
1:
    mov     [rdi + GB_F], dl
    ret

.alu_xor:
    xor     al, sil
    mov     [rdi + GB_A], al
    xor     edx, edx
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    mov     [rdi + GB_F], dl
    ret

.alu_or:
    or      al, sil
    mov     [rdi + GB_A], al
    xor     edx, edx
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    mov     [rdi + GB_F], dl
    ret

.alu_cp:
    mov     r8d, eax
    sub     eax, esi
    mov     edx, FLAG_N
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    test    eax, eax
    jns     2f
    or      edx, FLAG_C
2:
    and     r8d, 0x0F
    and     esi, 0x0F
    cmp     r8d, esi
    jae     3f
    or      edx, FLAG_H
3:
    mov     [rdi + GB_F], dl
    ret

# ------------------------------------------------------------------------------
# uint32_t cpu_step(MiloGB *gb [rdi]) -> eax = T-cycles consumed
# Complete Sharp LR35902 base (0x00..0xFF) + CB-prefix (0x00..0xFF) decoder.
# ------------------------------------------------------------------------------
cpu_step:
    push    rbx
    push    r12
    push    r13
    push    r14
    xor     r14d, r14d

    # Service pending interrupts if IME == 1
    cmp     byte ptr [rdi + GB_IME], 0
    je      .check_halt
    movzx   eax, byte ptr [rdi + GB_IO + IO_IF]
    and     al, byte ptr [rdi + GB_IE]
    and     eax, 0x1F
    jz      .check_halt

    mov     byte ptr [rdi + GB_IME], 0
    mov     byte ptr [rdi + GB_IME_DELAY], 0
    xor     ecx, ecx
.find_int:
    bt      eax, ecx
    jc      .service_int
    inc     ecx
    cmp     ecx, 5
    jb      .find_int
.service_int:
    # Waking from HALT usually adds one wait M-cycle; dot-5 VBlank/line-144
    # mode-2 edges arrive mid-M-cycle and wake at the next M-cycle directly.
    cmp     byte ptr [rdi + GB_HALTED], 0
    je      1f
    mov     byte ptr [rdi + GB_HALTED], 0
    cmp     byte ptr [rdi + GB_HALT_NOEXTRA], 0
    je      2f
    mov     byte ptr [rdi + GB_HALT_NOEXTRA], 0
    jmp     1f
2:  mov     esi, 4
    call    tick_n
1:
    # M-cycle accurate DMG interrupt dispatch: 2 internal wait M-cycles (8T),
    # push PC_hi (4T), push PC_lo (4T), jump to vector (4T).
    mov     esi, 8
    call    tick_n
    # DMG IE-push accuracy: push PC high byte to SP-1 BEFORE checking which IRQ vector fires.
    # If SP == 0x0000, writing PC_hi to 0xFFFF (IE) can redirect or cancel the interrupt (-> 0x0000)!
    movzx   r12d, word ptr [rdi + GB_PC]
    movzx   eax, word ptr [rdi + GB_SP]
    dec     eax
    mov     [rdi + GB_SP], ax
    mov     esi, eax
    mov     edx, r12d
    shr     edx, 8
    call    cycle_write

    # Re-evaluate pending interrupts (IE may have just been overwritten!)
    movzx   eax, byte ptr [rdi + GB_IO + IO_IF]
    and     al, byte ptr [rdi + GB_IE]
    and     eax, 0x1F
    mov     r13d, eax               # save re-evaluated pending mask

    # Push PC low byte to SP-2
    movzx   eax, word ptr [rdi + GB_SP]
    dec     eax
    mov     [rdi + GB_SP], ax
    mov     esi, eax
    mov     edx, r12d
    call    cycle_write

    test    r13d, r13d
    jz      .irq_cancelled
    xor     ecx, ecx
.find_int2:
    bt      r13d, ecx
    jc      .dispatch_int2
    inc     ecx
    cmp     ecx, 5
    jb      .find_int2
.dispatch_int2:
    movzx   edx, byte ptr [rdi + GB_IO + IO_IF]
    mov     r8d, 1
    shl     r8d, cl
    not     r8d
    and     edx, r8d
    or      edx, 0xE0
    mov     [rdi + GB_IO + IO_IF], dl
    shl     ecx, 3
    add     ecx, 0x0040
    mov     [rdi + GB_PC], cx
    mov     esi, 4
    call    tick_n
    mov     eax, r14d
    jmp     .step_ret
.irq_cancelled:
    mov     word ptr [rdi + GB_PC], 0x0000
    mov     esi, 4
    call    tick_n
    mov     eax, r14d
    jmp     .step_ret

.check_halt:
    cmp     byte ptr [rdi + GB_HALTED], 0
    je      .handle_ime_delay
    movzx   eax, byte ptr [rdi + GB_IO + IO_IF]
    and     al, byte ptr [rdi + GB_IE]
    and     eax, 0x1F
    jz      .stay_halted
    mov     byte ptr [rdi + GB_HALTED], 0
    jmp     .handle_ime_delay
.stay_halted:
    mov     eax, 4
    jmp     .finish_step

.handle_ime_delay:
    cmp     byte ptr [rdi + GB_IME_DELAY], 0
    je      .fetch_op
    mov     byte ptr [rdi + GB_IME_DELAY], 0
    mov     byte ptr [rdi + GB_IME], 1

.fetch_op:
    call    fetch8
    movzx   ebx, al
    mov     [rdi + GB_LAST_OPCODE], bl

    # ------------------------------------------------------------------
    # Quadrant dispatch by top 2 bits of opcode (00, 01, 10, 11)
    # ------------------------------------------------------------------
    cmp     ebx, 0x40
    jb      .quad_00
    cmp     ebx, 0x80
    jb      .quad_01
    cmp     ebx, 0xC0
    jb      .quad_10
    jmp     .quad_11

# ==============================================================================
# Quadrant 01: 0x40..0x7F (LD r, r' and HALT)
# ==============================================================================
.quad_01:
    cmp     ebx, 0x76
    je      .op_halt
    mov     r12d, ebx
    and     ebx, 7                 # src
    shr     r12d, 3
    and     r12d, 7                # dst
    cmp     ebx, 6
    je      .q01_mem
    cmp     r12d, 6
    je      .q01_mem
    mov     esi, ebx
    call    read_r8
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    jmp     .cyc4
.q01_mem:
    mov     esi, 4
    call    tick_to_t
    mov     esi, ebx
    call    read_r8
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    mov     esi, 8
    call    tick_to_t
    mov     eax, 8
    jmp     .step_ret

.op_halt:
    cmp     byte ptr [rdi + GB_IME], 0
    jne     .halt_ime1
    movzx   eax, byte ptr [rdi + GB_IO + IO_IF]
    and     al, byte ptr [rdi + GB_IE]
    and     eax, 0x1F
    jz      .normal_halt
    mov     byte ptr [rdi + GB_HALT_BUG], 1
    jmp     .cyc4
.halt_ime1:
    movzx   eax, byte ptr [rdi + GB_IO + IO_IF]
    and     al, byte ptr [rdi + GB_IE]
    and     eax, 0x1F
    jz      .normal_halt
    # EI; HALT with pending interrupt: push address of HALT itself
    dec     word ptr [rdi + GB_PC]
    jmp     .cyc4
.normal_halt:
    call    oam_dma_halt_quirk
    mov     byte ptr [rdi + GB_HALTED], 1
    jmp     .cyc4

# ==============================================================================
# Quadrant 10: 0x80..0xBF (ALU A, r — all 64 opcodes)
# ==============================================================================
.quad_10:
    mov     r12d, ebx
    shr     r12d, 3
    and     r12d, 7                # ALU op 0..7
    and     ebx, 7                 # src r8 0..7
    cmp     ebx, 6
    jne     .q10_reg
    mov     esi, 4
    call    tick_to_t
    mov     esi, 6
    call    read_r8
    mov     dl, al
    mov     ecx, r12d
    call    alu_a_op
    mov     esi, 8
    call    tick_to_t
    mov     eax, 8
    jmp     .step_ret
.q10_reg:
    mov     esi, ebx
    call    read_r8
    mov     dl, al
    mov     ecx, r12d
    call    alu_a_op
    jmp     .cyc4

# ==============================================================================
# Quadrant 00: 0x00..0x3F
# ==============================================================================
.quad_00:
    # Check low 3 bits for structured groups
    mov     eax, ebx
    and     eax, 7
    cmp     eax, 4                 # INC r8 (04,0C,14,1C,24,2C,34,3C)
    je      .q00_inc8
    cmp     eax, 5                 # DEC r8 (05,0D,15,1D,25,2D,35,3D)
    je      .q00_dec8
    cmp     eax, 6                 # LD r8, d8 (06,0E,16,1E,26,2E,36,3E)
    je      .q00_ld_d8

    cmp     ebx, 0x00              # NOP
    je      .cyc4
    cmp     ebx, 0x08              # LD (a16), SP
    je      .op_ld_a16_sp
    cmp     ebx, 0x10              # STOP
    je      .op_stop
    cmp     ebx, 0x18              # JR r8
    je      .op_jr_r8
    cmp     ebx, 0x20              # JR cc, r8
    je      .op_jr_cc
    cmp     ebx, 0x28
    je      .op_jr_cc
    cmp     ebx, 0x30
    je      .op_jr_cc
    cmp     ebx, 0x38
    je      .op_jr_cc

    cmp     eax, 1                 # LD rr, d16 (x1) / ADD HL, rr (x9)
    je      .q00_col1
    cmp     eax, 2                 # LD (BC/DE/HL+/HL-), A / A, (...)
    je      .q00_col2
    cmp     eax, 3                 # INC rr / DEC rr
    je      .q00_col3
    cmp     eax, 7                 # RLCA/RRCA/RLA/RRA/DAA/CPL/SCF/CCF
    je      .q00_col7

    inc     qword ptr [rdi + GB_UNIMPL_COUNT]
    jmp     .cyc4

.q00_inc8:
    mov     r12d, ebx
    shr     r12d, 3
    and     r12d, 7
    cmp     r12d, 6
    jne     .inc8_reg
    mov     esi, 4
    call    tick_to_t
    mov     esi, 6
    call    read_r8
    mov     r13d, eax
    push    rax
    mov     esi, 8
    call    tick_to_t
    pop     rax
    inc     al
    push    rax
    mov     dl, al
    mov     esi, 6
    call    write_r8
    mov     esi, 12
    call    tick_to_t
    pop     rax
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_C
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:  and     r13d, 0x0F
    cmp     r13d, 0x0F
    jne     2f
    or      edx, FLAG_H
2:  mov     [rdi + GB_F], dl
    mov     eax, 12
    jmp     .step_ret
.inc8_reg:
    mov     esi, r12d
    call    read_r8
    mov     r13d, eax              # old val
    inc     al
    push    rax
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    pop     rax
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_C
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    and     r13d, 0x0F
    cmp     r13d, 0x0F
    jne     2f
    or      edx, FLAG_H
2:
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.q00_dec8:
    mov     r12d, ebx
    shr     r12d, 3
    and     r12d, 7
    cmp     r12d, 6
    jne     .dec8_reg
    mov     esi, 4
    call    tick_to_t
    mov     esi, 6
    call    read_r8
    mov     r13d, eax
    push    rax
    mov     esi, 8
    call    tick_to_t
    pop     rax
    dec     al
    push    rax
    mov     dl, al
    mov     esi, 6
    call    write_r8
    mov     esi, 12
    call    tick_to_t
    pop     rax
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_C
    or      edx, FLAG_N
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:  and     r13d, 0x0F
    test    r13d, r13d
    jnz     2f
    or      edx, FLAG_H
2:  mov     [rdi + GB_F], dl
    mov     eax, 12
    jmp     .step_ret
.dec8_reg:
    mov     esi, r12d
    call    read_r8
    mov     r13d, eax              # old val
    dec     al
    push    rax
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    pop     rax
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_C
    or      edx, FLAG_N
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    and     r13d, 0x0F
    test    r13d, r13d
    jnz     2f
    or      edx, FLAG_H
2:
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.q00_ld_d8:
    mov     r12d, ebx
    shr     r12d, 3
    and     r12d, 7
    call    fetch8
    cmp     r12d, 6
    jne     .ld8_reg
    push    rax
    mov     esi, 8
    call    tick_to_t
    pop     rax
    mov     dl, al
    mov     esi, 6
    call    write_r8
    mov     esi, 12
    call    tick_to_t
    mov     eax, 12
    jmp     .step_ret
.ld8_reg:
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    jmp     .cyc8

.q00_col1:
    mov     r12d, ebx
    shr     r12d, 4
    and     r12d, 3                # rr = 0..3
    test    ebx, 0x08
    jnz     .op_add_hl_rr
    # LD rr, d16 (M-cycle accurate: M1 opcode, M2 lo, M3 hi)
    mov     esi, 4
    call    tick_to_t
    call    fetch8
    movzx   r13d, al
    mov     esi, 8
    call    tick_to_t
    call    fetch8
    shl     eax, 8
    or      eax, r13d
    mov     edx, eax
    mov     ecx, r12d
    call    write_rr
    mov     esi, 12
    call    tick_to_t
    mov     eax, 12
    jmp     .step_ret

.op_add_hl_rr:
    mov     ecx, r12d
    call    read_rr
    movzx   esi, ax                # operand rr
    movzx   eax, byte ptr [rdi + GB_H]
    shl     eax, 8
    or      al, byte ptr [rdi + GB_L]
    mov     r8d, eax               # old HL
    add     eax, esi
    mov     [rdi + GB_L], al
    mov     [rdi + GB_H], ah
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_Z            # preserve Z, clear N
    cmp     eax, 0x10000
    jb      1f
    or      edx, FLAG_C
1:
    and     r8d, 0x0FFF
    and     esi, 0x0FFF
    add     r8d, esi
    cmp     r8d, 0x1000
    jb      2f
    or      edx, FLAG_H
2:
    mov     [rdi + GB_F], dl
    jmp     .cyc8

.q00_col2:
    cmp     ebx, 0x02              # LD (BC), A
    je      1f
    cmp     ebx, 0x0A              # LD A, (BC)
    je      2f
    cmp     ebx, 0x12              # LD (DE), A
    je      3f
    cmp     ebx, 0x1A              # LD A, (DE)
    je      4f
    cmp     ebx, 0x22              # LD (HL+), A
    je      5f
    cmp     ebx, 0x2A              # LD A, (HL+)
    je      6f
    cmp     ebx, 0x32              # LD (HL-), A
    je      7f
    # 0x3A: LD A, (HL-)
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 2
    call    read_rr
    mov     r12d, eax
    and     eax, 0xFF00
    cmp     eax, 0xFE00
    jne     9f
    call    ppu_oam_corrupt_read_incdec
9:  mov     esi, r12d
    call    cycle_read
    mov     [rdi + GB_A], al
    dec     r12d
    mov     edx, r12d
    mov     ecx, 2
    call    write_rr
    mov     esi, 8
    call    tick_to_t
    mov     eax, 8
    jmp     .step_ret
1:
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 0
    call    read_rr
    mov     esi, eax
    mov     dl, [rdi + GB_A]
    call    cycle_write
    mov     eax, 8
    jmp     .step_ret
2:
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 0
    call    read_rr
    mov     esi, eax
    call    cycle_read
    mov     [rdi + GB_A], al
    mov     eax, 8
    jmp     .step_ret
3:
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 1
    call    read_rr
    mov     esi, eax
    mov     dl, [rdi + GB_A]
    call    cycle_write
    mov     eax, 8
    jmp     .step_ret
4:
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 1
    call    read_rr
    mov     esi, eax
    call    cycle_read
    mov     [rdi + GB_A], al
    mov     eax, 8
    jmp     .step_ret
5:
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 2
    call    read_rr
    mov     r12d, eax
    mov     esi, eax
    mov     dl, [rdi + GB_A]
    call    cycle_write
    inc     r12d
    mov     edx, r12d
    mov     ecx, 2
    call    write_rr
    mov     esi, 8
    call    tick_to_t
    mov     eax, 8
    jmp     .step_ret
6:
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 2
    call    read_rr
    mov     r12d, eax
    and     eax, 0xFF00
    cmp     eax, 0xFE00
    jne     9f
    call    ppu_oam_corrupt_read_incdec
9:  mov     esi, r12d
    call    cycle_read
    mov     [rdi + GB_A], al
    inc     r12d
    mov     edx, r12d
    mov     ecx, 2
    call    write_rr
    mov     esi, 8
    call    tick_to_t
    mov     eax, 8
    jmp     .step_ret
7:
    mov     esi, 4
    call    tick_to_t
    mov     ecx, 2
    call    read_rr
    mov     r12d, eax
    mov     esi, eax
    mov     dl, [rdi + GB_A]
    call    cycle_write
    dec     r12d
    mov     edx, r12d
    mov     ecx, 2
    call    write_rr
    mov     esi, 8
    call    tick_to_t
    mov     eax, 8
    jmp     .step_ret

.q00_col3:
    mov     r12d, ebx
    shr     r12d, 4
    and     r12d, 3
    mov     ecx, r12d
    call    read_rr
    push    rax
    and     eax, 0xFF00
    cmp     eax, 0xFE00
    jne     9f
    mov     esi, 4
    call    tick_to_t
    call    ppu_oam_corrupt_write
    pop     rax
    test    ebx, 0x08
    jnz     11f
    inc     eax
    jmp     12f
11: dec     eax
12: mov     edx, eax
    mov     ecx, r12d
    call    write_rr
    mov     esi, 8
    call    tick_to_t
    mov     eax, 8
    jmp     .step_ret
9:  pop     rax
    test    ebx, 0x08
    jnz     1f
    inc     eax
    jmp     2f
1:
    dec     eax
2:
    mov     edx, eax
    mov     ecx, r12d
    call    write_rr
    jmp     .cyc8

.q00_col7:
    cmp     ebx, 0x07              # RLCA
    je      .op_rlca
    cmp     ebx, 0x0F              # RRCA
    je      .op_rrca
    cmp     ebx, 0x17              # RLA
    je      .op_rla
    cmp     ebx, 0x1F              # RRA
    je      .op_rra
    cmp     ebx, 0x27              # DAA
    je      .op_daa
    cmp     ebx, 0x2F              # CPL
    je      .op_cpl
    cmp     ebx, 0x37              # SCF
    je      .op_scf
    # 0x3F: CCF
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_Z | FLAG_C
    xor     edx, FLAG_C
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.op_rlca:
    movzx   eax, byte ptr [rdi + GB_A]
    mov     edx, eax
    shr     edx, 7
    shl     al, 1
    or      al, dl
    mov     [rdi + GB_A], al
    shl     dl, 4
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.op_rrca:
    movzx   eax, byte ptr [rdi + GB_A]
    mov     edx, eax
    and     edx, 1
    shl     edx, 7
    shr     al, 1
    or      al, dl
    mov     [rdi + GB_A], al
    shr     edx, 3                 # bit 7 -> FLAG_C (0x10)
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.op_rla:
    movzx   eax, byte ptr [rdi + GB_A]
    movzx   ecx, byte ptr [rdi + GB_F]
    shr     ecx, 4
    and     ecx, 1                 # old C
    mov     edx, eax
    shr     edx, 7                 # new C
    shl     al, 1
    or      al, cl
    mov     [rdi + GB_A], al
    shl     dl, 4
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.op_rra:
    movzx   eax, byte ptr [rdi + GB_A]
    movzx   ecx, byte ptr [rdi + GB_F]
    shl     ecx, 3
    and     ecx, 0x80              # old C at bit 7
    mov     edx, eax
    and     edx, 1                 # new C
    shr     al, 1
    or      al, cl
    mov     [rdi + GB_A], al
    shl     dl, 4
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.op_daa:
    movzx   eax, byte ptr [rdi + GB_A]
    movzx   edx, byte ptr [rdi + GB_F]
    xor     ecx, ecx               # adj
    test    edx, FLAG_N
    jnz     .daa_sub
    test    edx, FLAG_H
    jnz     1f
    mov     r8d, eax
    and     r8d, 0x0F
    cmp     r8d, 9
    jbe     2f
1:
    or      ecx, 0x06
2:
    test    edx, FLAG_C
    jnz     3f
    cmp     eax, 0x99
    jbe     4f
3:
    or      ecx, 0x60
    or      edx, FLAG_C
4:
    add     eax, ecx
    jmp     .daa_done
.daa_sub:
    test    edx, FLAG_H
    jz      5f
    or      ecx, 0x06
5:
    test    edx, FLAG_C
    jz      6f
    or      ecx, 0x60
6:
    sub     eax, ecx
.daa_done:
    mov     [rdi + GB_A], al
    and     edx, FLAG_N | FLAG_C
    test    al, al
    jnz     7f
    or      edx, FLAG_Z
7:
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.op_cpl:
    not     byte ptr [rdi + GB_A]
    or      byte ptr [rdi + GB_F], FLAG_N | FLAG_H
    jmp     .cyc4

.op_scf:
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_Z
    or      edx, FLAG_C
    mov     [rdi + GB_F], dl
    jmp     .cyc4

.op_ld_a16_sp:
    call    fetch16
    movzx   esi, ax
    movzx   edx, word ptr [rdi + GB_SP]
    call    mmu_write16
    mov     eax, 20
    jmp     .finish_step

.op_stop:
    call    fetch8
    mov     byte ptr [rdi + GB_STOPPED], 1
    jmp     .cyc4

.op_jr_r8:
    call    fetch8
    movsx   eax, al
    add     word ptr [rdi + GB_PC], ax
    jmp     .cyc12

.op_jr_cc:
    call    fetch8
    movsx   r12d, al
    mov     ecx, ebx
    sub     ecx, 0x20
    shr     ecx, 3
    call    test_cond
    test    eax, eax
    jz      .cyc8
    add     word ptr [rdi + GB_PC], r12w
    jmp     .cyc12

# ==============================================================================
# Quadrant 11: 0xC0..0xFF
# ==============================================================================
.quad_11:
    # Check CB prefix first
    cmp     ebx, 0xCB
    je      .op_cb_prefix

    # Immediate ALU: C6, CE, D6, DE, E6, EE, F6, FE (low 3 bits == 6)
    mov     eax, ebx
    and     eax, 7
    cmp     eax, 6
    je      .op_alu_d8

    # RST 00..38 (low 3 bits == 7)
    cmp     eax, 7
    je      .op_rst

    # PUSH (C5,D5,E5,F5) and POP (C1,D1,E1,F1)
    cmp     ebx, 0xC5
    je      .op_push_bc
    cmp     ebx, 0xD5
    je      .op_push_de
    cmp     ebx, 0xE5
    je      .op_push_hl
    cmp     ebx, 0xF5
    je      .op_push_af
    cmp     ebx, 0xC1
    je      .op_pop_bc
    cmp     ebx, 0xD1
    je      .op_pop_de
    cmp     ebx, 0xE1
    je      .op_pop_hl
    cmp     ebx, 0xF1
    je      .op_pop_af

    # Jumps/Calls/Returns
    cmp     ebx, 0xC3
    je      .op_jp_a16
    cmp     ebx, 0xE9
    je      .op_jp_hl
    cmp     ebx, 0xC2
    je      .op_jp_cc
    cmp     ebx, 0xCA
    je      .op_jp_cc
    cmp     ebx, 0xD2
    je      .op_jp_cc
    cmp     ebx, 0xDA
    je      .op_jp_cc

    cmp     ebx, 0xCD
    je      .op_call_a16
    cmp     ebx, 0xC4
    je      .op_call_cc
    cmp     ebx, 0xCC
    je      .op_call_cc
    cmp     ebx, 0xD4
    je      .op_call_cc
    cmp     ebx, 0xDC
    je      .op_call_cc

    cmp     ebx, 0xC9
    je      .op_ret
    cmp     ebx, 0xD9
    je      .op_reti
    cmp     ebx, 0xC0
    je      .op_ret_cc
    cmp     ebx, 0xC8
    je      .op_ret_cc
    cmp     ebx, 0xD0
    je      .op_ret_cc
    cmp     ebx, 0xD8
    je      .op_ret_cc

    # Misc memory & SP ops
    cmp     ebx, 0xE0
    je      .op_ldh_a8_a
    cmp     ebx, 0xF0
    je      .op_ldh_a_a8
    cmp     ebx, 0xE2
    je      .op_ld_c_a
    cmp     ebx, 0xF2
    je      .op_ld_a_c
    cmp     ebx, 0xEA
    je      .op_ld_a16_a
    cmp     ebx, 0xFA
    je      .op_ld_a_a16
    cmp     ebx, 0xE8
    je      .op_add_sp_e8
    cmp     ebx, 0xF8
    je      .op_ld_hl_sp_e8
    cmp     ebx, 0xF9
    je      .op_ld_sp_hl
    cmp     ebx, 0xF3
    je      .op_di
    cmp     ebx, 0xFB
    je      .op_ei

    # Truly invalid DMG opcodes (D3,DB,DD,E3,E4,EB,EC,ED,F4,FC,FD)
    inc     qword ptr [rdi + GB_UNIMPL_COUNT]
    jmp     .cyc4

.op_alu_d8:
    mov     r12d, ebx
    shr     r12d, 3
    and     r12d, 7
    call    fetch8
    mov     dl, al
    mov     ecx, r12d
    call    alu_a_op
    jmp     .cyc8

.op_rst:
    mov     esi, 8
    call    tick_to_t
    movzx   esi, word ptr [rdi + GB_PC]
    call    push16_m
    and     ebx, 0x38
    mov     [rdi + GB_PC], bx
    mov     eax, 16
    jmp     .step_ret

.op_push_bc:
    mov     esi, 4
    call    tick_to_t
    movzx   eax, word ptr [rdi + GB_SP]
    and     eax, 0xFF00
    cmp     eax, 0xFE00
    jne     9f
    call    ppu_oam_corrupt_write
9:  mov     esi, 8
    call    tick_to_t
    mov     ecx, 0
    call    read_rr
    mov     esi, eax
    call    push16_m
    mov     eax, 16
    jmp     .step_ret
.op_push_de:
    mov     esi, 4
    call    tick_to_t
    movzx   eax, word ptr [rdi + GB_SP]
    and     eax, 0xFF00
    cmp     eax, 0xFE00
    jne     9f
    call    ppu_oam_corrupt_write
9:  mov     esi, 8
    call    tick_to_t
    mov     ecx, 1
    call    read_rr
    mov     esi, eax
    call    push16_m
    mov     eax, 16
    jmp     .step_ret
.op_push_hl:
    mov     esi, 4
    call    tick_to_t
    movzx   eax, word ptr [rdi + GB_SP]
    and     eax, 0xFF00
    cmp     eax, 0xFE00
    jne     9f
    call    ppu_oam_corrupt_write
9:  mov     esi, 8
    call    tick_to_t
    mov     ecx, 2
    call    read_rr
    mov     esi, eax
    call    push16_m
    mov     eax, 16
    jmp     .step_ret
.op_push_af:
    mov     esi, 4
    call    tick_to_t
    movzx   eax, word ptr [rdi + GB_SP]
    and     eax, 0xFF00
    cmp     eax, 0xFE00
    jne     9f
    call    ppu_oam_corrupt_write
9:  mov     esi, 8
    call    tick_to_t
    movzx   esi, byte ptr [rdi + GB_A]
    shl     esi, 8
    or      sil, byte ptr [rdi + GB_F]
    call    push16_m
    mov     eax, 16
    jmp     .step_ret

.op_pop_bc:
    mov     esi, 4
    call    tick_to_t
    call    pop16_m
    mov     edx, eax
    mov     ecx, 0
    call    write_rr
    mov     eax, 12
    jmp     .step_ret
.op_pop_de:
    mov     esi, 4
    call    tick_to_t
    call    pop16_m
    mov     edx, eax
    mov     ecx, 1
    call    write_rr
    mov     eax, 12
    jmp     .step_ret
.op_pop_hl:
    mov     esi, 4
    call    tick_to_t
    call    pop16_m
    mov     edx, eax
    mov     ecx, 2
    call    write_rr
    mov     eax, 12
    jmp     .step_ret
.op_pop_af:
    mov     esi, 4
    call    tick_to_t
    call    pop16_m
    and     al, 0xF0
    mov     [rdi + GB_F], al
    mov     [rdi + GB_A], ah
    mov     eax, 12
    jmp     .step_ret

.op_jp_a16:
    call    fetch16
    mov     [rdi + GB_PC], ax
    jmp     .cyc16

.op_jp_hl:
    mov     ecx, 2
    call    read_rr
    mov     [rdi + GB_PC], ax
    jmp     .cyc4

.op_jp_cc:
    mov     esi, 4
    call    tick_to_t
    call    fetch8
    movzx   r12d, al
    mov     esi, 8
    call    tick_to_t
    call    fetch8
    shl     eax, 8
    or      r12d, eax
    mov     esi, 12
    call    tick_to_t
    mov     ecx, ebx
    sub     ecx, 0xC2
    shr     ecx, 3
    call    test_cond
    test    eax, eax
    jz      .jp_cc_nt
    mov     [rdi + GB_PC], r12w
    mov     eax, 16
    jmp     .finish_step
.jp_cc_nt:
    mov     eax, 12
    jmp     .step_ret

.op_call_a16:
    call    fetch16
    movzx   r12d, ax
    mov     esi, 16
    call    tick_to_t
    movzx   esi, word ptr [rdi + GB_PC]
    call    push16_m
    mov     [rdi + GB_PC], r12w
    mov     eax, 24
    jmp     .step_ret

.op_call_cc:
    call    fetch16
    movzx   r12d, ax
    mov     ecx, ebx
    sub     ecx, 0xC4
    shr     ecx, 3
    call    test_cond
    test    eax, eax
    jz      .cyc12
    mov     esi, 16
    call    tick_to_t
    movzx   esi, word ptr [rdi + GB_PC]
    call    push16_m
    mov     [rdi + GB_PC], r12w
    mov     eax, 24
    jmp     .step_ret

.op_ret:
    mov     esi, 4
    call    tick_to_t
    call    pop16_m
    mov     [rdi + GB_PC], ax
    mov     eax, 16
    jmp     .finish_step

.op_reti:
    mov     esi, 4
    call    tick_to_t
    call    pop16_m
    mov     [rdi + GB_PC], ax
    mov     byte ptr [rdi + GB_IME], 1
    mov     eax, 16
    jmp     .finish_step

.op_ret_cc:
    mov     esi, 8
    call    tick_to_t
    mov     ecx, ebx
    sub     ecx, 0xC0
    shr     ecx, 3
    call    test_cond
    test    eax, eax
    jz      .ret_cc_nt
    call    pop16_m
    mov     [rdi + GB_PC], ax
    mov     eax, 20
    jmp     .finish_step
.ret_cc_nt:
    mov     eax, 8
    jmp     .step_ret

.op_ldh_a8_a:
    call    fetch8
    movzx   ebx, al
    mov     esi, 8
    call    tick_to_t
    mov     esi, ebx
    or      esi, 0xFF00
    mov     dl, [rdi + GB_A]
    call    cycle_write
    mov     eax, 12
    jmp     .step_ret

.op_ldh_a_a8:
    call    fetch8
    movzx   ebx, al
    mov     esi, 8
    call    tick_to_t
    mov     esi, ebx
    or      esi, 0xFF00
    call    cycle_read
    mov     [rdi + GB_A], al
    mov     eax, 12
    jmp     .step_ret

.op_ld_c_a:
    mov     esi, 4
    call    tick_to_t
    movzx   esi, byte ptr [rdi + GB_C]
    or      esi, 0xFF00
    mov     dl, [rdi + GB_A]
    call    cycle_write
    mov     eax, 8
    jmp     .step_ret

.op_ld_a_c:
    mov     esi, 4
    call    tick_to_t
    movzx   esi, byte ptr [rdi + GB_C]
    or      esi, 0xFF00
    call    cycle_read
    mov     [rdi + GB_A], al
    mov     eax, 8
    jmp     .step_ret

.op_ld_a16_a:
    call    fetch16
    movzx   ebx, ax
    mov     esi, 12
    call    tick_to_t
    mov     esi, ebx
    mov     dl, [rdi + GB_A]
    call    cycle_write
    mov     eax, 16
    jmp     .step_ret

.op_ld_a_a16:
    call    fetch16
    movzx   ebx, ax
    mov     esi, 12
    call    tick_to_t
    mov     esi, ebx
    call    cycle_read
    mov     [rdi + GB_A], al
    mov     eax, 16
    jmp     .step_ret

.op_add_sp_e8:
    call    fetch8
    movsx   r8d, al
    movzx   eax, word ptr [rdi + GB_SP]
    mov     r9d, eax
    add     eax, r8d
    mov     [rdi + GB_SP], ax
    xor     edx, edx
    mov     ecx, r9d
    and     ecx, 0x0F
    mov     esi, r8d
    and     esi, 0x0F
    add     ecx, esi
    cmp     ecx, 0x10
    jb      1f
    or      edx, FLAG_H
1:
    mov     ecx, r9d
    and     ecx, 0xFF
    mov     esi, r8d
    and     esi, 0xFF
    add     ecx, esi
    cmp     ecx, 0x100
    jb      2f
    or      edx, FLAG_C
2:
    mov     [rdi + GB_F], dl
    jmp     .cyc16

.op_ld_hl_sp_e8:
    call    fetch8
    movsx   r8d, al
    movzx   eax, word ptr [rdi + GB_SP]
    mov     r9d, eax
    add     eax, r8d
    mov     [rdi + GB_L], al
    mov     [rdi + GB_H], ah
    xor     edx, edx
    mov     ecx, r9d
    and     ecx, 0x0F
    mov     esi, r8d
    and     esi, 0x0F
    add     ecx, esi
    cmp     ecx, 0x10
    jb      1f
    or      edx, FLAG_H
1:
    mov     ecx, r9d
    and     ecx, 0xFF
    mov     esi, r8d
    and     esi, 0xFF
    add     ecx, esi
    cmp     ecx, 0x100
    jb      2f
    or      edx, FLAG_C
2:
    mov     [rdi + GB_F], dl
    jmp     .cyc12

.op_ld_sp_hl:
    mov     ecx, 2
    call    read_rr
    mov     [rdi + GB_SP], ax
    jmp     .cyc8

.op_di:
    mov     byte ptr [rdi + GB_IME], 0
    mov     byte ptr [rdi + GB_IME_DELAY], 0
    jmp     .cyc4

.op_ei:
    mov     byte ptr [rdi + GB_IME_DELAY], 1
    jmp     .cyc4

# ==============================================================================
# CB-Prefix: Complete 256-opcode bit/shift/rotate engine
# ==============================================================================
.op_cb_prefix:
    call    fetch8
    movzx   ebx, al
    mov     r12d, ebx
    and     r12d, 7                # operand r (0..7)
    mov     r13d, ebx
    shr     r13d, 3
    and     r13d, 7                # sub-op or bit index (0..7)

    cmp     r12d, 6
    jne     .cb_read_reg
    mov     esi, 8
    call    tick_to_t
    mov     esi, 6
    call    read_r8
    movzx   eax, al
    push    rax
    mov     esi, 12
    call    tick_to_t
    pop     rax
    jmp     .cb_read_done
.cb_read_reg:
    mov     esi, r12d
    call    read_r8
    movzx   eax, al                # current byte
.cb_read_done:

    cmp     ebx, 0x40
    jb      .cb_rot_shift
    cmp     ebx, 0x80
    jb      .cb_bit
    cmp     ebx, 0xC0
    jb      .cb_res
    jmp     .cb_set

.cb_bit:
    mov     ecx, r13d
    movzx   edx, byte ptr [rdi + GB_F]
    and     edx, FLAG_C
    or      edx, FLAG_H
    bt      eax, ecx
    jc      1f
    or      edx, FLAG_Z
1:
    mov     [rdi + GB_F], dl
    cmp     r12d, 6
    jne     .cyc8
    mov     eax, 12
    jmp     .step_ret

.cb_res:
    mov     ecx, r13d
    btr     eax, ecx
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    cmp     r12d, 6
    jne     .cyc8
    mov     eax, 16
    jmp     .finish_step

.cb_set:
    mov     ecx, r13d
    bts     eax, ecx
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    cmp     r12d, 6
    jne     .cyc8
    mov     eax, 16
    jmp     .finish_step

.cb_rot_shift:
    xor     edx, edx               # new flags
    cmp     r13d, 0                # RLC
    je      .cb_rlc
    cmp     r13d, 1                # RRC
    je      .cb_rrc
    cmp     r13d, 2                # RL
    je      .cb_rl
    cmp     r13d, 3                # RR
    je      .cb_rr
    cmp     r13d, 4                # SLA
    je      .cb_sla
    cmp     r13d, 5                # SRA
    je      .cb_sra
    cmp     r13d, 6                # SWAP
    je      .cb_swap
    # 7: SRL
    test    eax, 1
    jz      1f
    or      edx, FLAG_C
1:
    shr     al, 1
    jmp     .cb_write_res

.cb_rlc:
    mov     ecx, eax
    shr     ecx, 7
    shl     al, 1
    or      al, cl
    shl     ecx, 4
    mov     edx, ecx
    jmp     .cb_write_res

.cb_rrc:
    mov     ecx, eax
    and     ecx, 1
    shr     al, 1
    mov     r8d, ecx
    shl     r8d, 7
    or      al, r8b
    shl     ecx, 4
    mov     edx, ecx
    jmp     .cb_write_res

.cb_rl:
    movzx   ecx, byte ptr [rdi + GB_F]
    shr     ecx, 4
    and     ecx, 1
    test    eax, 0x80
    jz      1f
    or      edx, FLAG_C
1:
    shl     al, 1
    or      al, cl
    jmp     .cb_write_res

.cb_rr:
    movzx   ecx, byte ptr [rdi + GB_F]
    shl     ecx, 3
    and     ecx, 0x80
    test    eax, 1
    jz      1f
    or      edx, FLAG_C
1:
    shr     al, 1
    or      al, cl
    jmp     .cb_write_res

.cb_sla:
    test    eax, 0x80
    jz      1f
    or      edx, FLAG_C
1:
    shl     al, 1
    jmp     .cb_write_res

.cb_sra:
    test    eax, 1
    jz      1f
    or      edx, FLAG_C
1:
    mov     ecx, eax
    and     ecx, 0x80
    shr     al, 1
    or      al, cl
    jmp     .cb_write_res

.cb_swap:
    rol     al, 4
    # flags remain 0 except Z below

.cb_write_res:
    test    al, al
    jnz     1f
    or      edx, FLAG_Z
1:
    mov     [rdi + GB_F], dl
    mov     dl, al
    mov     esi, r12d
    call    write_r8
    cmp     r12d, 6
    jne     .cyc8
    mov     eax, 16
    jmp     .finish_step

# Cycle exit trampolines
.cyc4:
    mov     eax, 4
    jmp     .finish_step
.cyc8:
    mov     eax, 8
    jmp     .finish_step
.cyc12:
    mov     eax, 12
    jmp     .finish_step
.cyc16:
    mov     eax, 16

.finish_step:
    mov     r12d, eax
    mov     esi, r12d
    call    tick_to_t
    mov     eax, r12d
.step_ret:
    pop     r14
    pop     r13
    pop     r12
    pop     rbx
    ret
