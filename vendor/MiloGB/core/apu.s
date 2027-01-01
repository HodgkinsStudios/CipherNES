.intel_syntax noprefix
.include "core/defs.inc"

.section .rodata
duty_tbl:
    .byte 0, 0, 0, 0, 0, 0, 0, 1   # 12.5%
    .byte 1, 0, 0, 0, 0, 0, 0, 1   # 25%
    .byte 1, 0, 0, 0, 0, 1, 1, 1   # 50%
    .byte 0, 1, 1, 1, 1, 1, 1, 0   # 75%

noise_div_tbl:
    .word 8, 16, 32, 48, 64, 80, 96, 112


apu_read_masks:
    # 0xFF10..0xFF26 (NR10..NR52) DMG read OR-masks
    .byte 0x80, 0x3F, 0x00, 0xFF, 0xBF   # NR10..NR14
    .byte 0xFF, 0x3F, 0x00, 0xFF, 0xBF   # 0x15, NR21..NR24
    .byte 0x7F, 0xFF, 0x9F, 0xFF, 0xBF   # NR30..NR34
    .byte 0xFF, 0xFF, 0x00, 0x00, 0xBF   # 0x1F, NR41..NR44
    .byte 0x00, 0x00, 0x70               # NR50, NR51, NR52

.text
.global apu_reset
.global apu_write_io
.global apu_read_io
.global apu_step
.global apu_clock_fs

apu_reset:
    mov     word ptr [rdi + GB_APU_FS_COUNTER], 0
    mov     byte ptr [rdi + GB_APU_FS_STEP], 7
    mov     word ptr [rdi + GB_APU_SAMP_CNT], 0
    mov     word ptr [rdi + GB_APU_BUF_COUNT], 0

    mov     word ptr [rdi + GB_CH1_TIMER], 0
    mov     byte ptr [rdi + GB_CH1_DUTY_POS], 0
    mov     byte ptr [rdi + GB_CH1_VOL], 0
    mov     byte ptr [rdi + GB_CH1_ENV_CNT], 0
    mov     byte ptr [rdi + GB_CH1_LEN], 0
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
    mov     byte ptr [rdi + GB_CH1_SWEEP_CNT], 0
    mov     word ptr [rdi + GB_CH1_SHADOW_F], 0

    mov     word ptr [rdi + GB_CH2_TIMER], 0
    mov     byte ptr [rdi + GB_CH2_DUTY_POS], 0
    mov     byte ptr [rdi + GB_CH2_VOL], 0
    mov     byte ptr [rdi + GB_CH2_ENV_CNT], 0
    mov     byte ptr [rdi + GB_CH2_LEN], 0
    mov     byte ptr [rdi + GB_CH2_ENABLED], 0

    mov     word ptr [rdi + GB_CH3_TIMER], 0
    mov     byte ptr [rdi + GB_CH3_POS], 0
    mov     byte ptr [rdi + GB_CH3_ENABLED], 0
    mov     word ptr [rdi + GB_CH3_LEN], 0

    mov     word ptr [rdi + GB_CH4_TIMER], 0
    mov     word ptr [rdi + GB_CH4_LFSR], 0x7FFF
    mov     byte ptr [rdi + GB_CH4_VOL], 0
    mov     byte ptr [rdi + GB_CH4_ENV_CNT], 0
    mov     byte ptr [rdi + GB_CH4_LEN], 0
    mov     byte ptr [rdi + GB_CH4_ENABLED], 0

    mov     byte ptr [rdi + GB_IO + IO_NR10], 0x80
    mov     byte ptr [rdi + GB_IO + IO_NR11], 0xBF
    mov     byte ptr [rdi + GB_IO + IO_NR12], 0xF3
    mov     byte ptr [rdi + GB_IO + IO_NR14], 0xBF
    mov     byte ptr [rdi + GB_IO + IO_NR21], 0x3F
    mov     byte ptr [rdi + GB_IO + IO_NR22], 0x00
    mov     byte ptr [rdi + GB_IO + IO_NR24], 0xBF
    mov     byte ptr [rdi + GB_IO + IO_NR30], 0x7F
    mov     byte ptr [rdi + GB_IO + IO_NR32], 0x9F
    mov     byte ptr [rdi + GB_IO + IO_NR42], 0x00
    mov     byte ptr [rdi + GB_IO + IO_NR43], 0x00
    mov     byte ptr [rdi + GB_IO + IO_NR50], 0x77
    mov     byte ptr [rdi + GB_IO + IO_NR51], 0xF3
    mov     byte ptr [rdi + GB_IO + IO_NR52], 0xF1
    ret

apu_write_io:
    cmp     eax, IO_WAVE
    jae     .write_wave
    cmp     eax, IO_NR52
    je      .write_nr52
    test    byte ptr [rdi + GB_IO + IO_NR52], 0x80
    jnz     .apu_powered_on
    # DMG quirk: length counters (NR11, NR21, NR31, NR41) remain writable when powered off
    cmp     eax, IO_NR11
    je      .apu_w_len_only
    cmp     eax, IO_NR21
    je      .apu_w_len_only
    cmp     eax, IO_NR31
    je      .apu_w_len_only
    cmp     eax, IO_NR41
    je      .apu_w_len_only
    ret
.apu_w_len_only:
    # DMG quirk: length counters remain writable while powered off, duty bits do NOT.
    jmp     .load_len_imm
.write_nr52:
    jmp     .check_power
.apu_powered_on:
    movzx   r10d, byte ptr [rdi + GB_IO + rax]   # save previous reg value (for NRx4 len enable edge)
    mov     [rdi + GB_IO + rax], dl
    cmp     eax, IO_NR10
    je      .write_nr10
    cmp     eax, IO_NR11
    je      .load_len_imm
    cmp     eax, IO_NR21
    je      .load_len_imm
    cmp     eax, IO_NR31
    je      .load_len_imm
    cmp     eax, IO_NR41
    je      .load_len_imm
    cmp     eax, IO_NR12
    je      .dac_ch1
    cmp     eax, IO_NR22
    je      .dac_ch2
    cmp     eax, IO_NR30
    je      .dac_ch3
    cmp     eax, IO_NR42
    je      .dac_ch4
    cmp     eax, IO_NR14
    je      .trig_ch1
    cmp     eax, IO_NR24
    je      .trig_ch2
    cmp     eax, IO_NR34
    je      .trig_ch3
    cmp     eax, IO_NR44
    je      .trig_ch4
    cmp     eax, IO_NR52
    je      .check_power
    ret



.write_nr10:
    # DMG quirk: clearing negate bit (3) after a negate calculation disables CH1
    test    r10d, 0x08
    jz      .apu_w_done
    test    dl, 0x08
    jnz     .apu_w_done
    test    byte ptr [rdi + GB_CH1_SWEEP_CNT], 0x40
    jz      .apu_w_done
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
    ret

.dac_ch1:
    test    dl, 0xF8
    jnz     .apu_w_done
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
    ret
.dac_ch2:
    test    dl, 0xF8
    jnz     .apu_w_done
    mov     byte ptr [rdi + GB_CH2_ENABLED], 0
    ret
.dac_ch3:
    test    dl, 0x80
    jnz     .apu_w_done
    mov     byte ptr [rdi + GB_CH3_ENABLED], 0
    ret
.dac_ch4:
    test    dl, 0xF8
    jnz     .apu_w_done
    mov     byte ptr [rdi + GB_CH4_ENABLED], 0
    ret

.load_len_imm:
    movzx   ecx, dl
    cmp     eax, IO_NR11
    jne     1f
    and     ecx, 0x3F
    mov     eax, 64
    sub     eax, ecx
    mov     [rdi + GB_CH1_LEN], al
    ret
1:  cmp     eax, IO_NR21
    jne     2f
    and     ecx, 0x3F
    mov     eax, 64
    sub     eax, ecx
    mov     [rdi + GB_CH2_LEN], al
    ret
2:  cmp     eax, IO_NR31
    jne     3f
    mov     eax, 256
    sub     eax, ecx
    mov     [rdi + GB_CH3_LEN], ax
    ret
3:  and     ecx, 0x3F
    mov     eax, 64
    sub     eax, ecx
    mov     [rdi + GB_CH4_LEN], al
    ret

.trig_ch1:
    # Extra length clock if length enable transitioned 0->1 during first half (odd FS step)
    test    r10d, 0x40
    jnz     .t1_no_extlen
    test    dl, 0x40
    jz      .t1_no_extlen
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     .t1_no_extlen
    movzx   eax, byte ptr [rdi + GB_CH1_LEN]
    test    eax, eax
    jz      .t1_no_extlen
    dec     al
    mov     [rdi + GB_CH1_LEN], al
    jnz     .t1_no_extlen
    test    dl, 0x80
    jnz     .t1_no_extlen
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
.t1_no_extlen:
    test    dl, 0x80
    jz      .apu_w_done
    movzx   ecx, byte ptr [rdi + GB_IO + IO_NR12]
    test    ecx, 0xF8
    jz      .t1_dac_off
    mov     byte ptr [rdi + GB_CH1_ENABLED], 1
    jmp     .t1_dac_ok
.t1_dac_off:
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
.t1_dac_ok:
    mov     eax, ecx
    shr     eax, 4
    mov     [rdi + GB_CH1_VOL], al
    and     ecx, 0x07
    mov     [rdi + GB_CH1_ENV_CNT], cl
    cmp     byte ptr [rdi + GB_CH1_LEN], 0
    jne     1f
    mov     byte ptr [rdi + GB_CH1_LEN], 64
    test    dl, 0x40
    jz      1f
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     1f
    mov     byte ptr [rdi + GB_CH1_LEN], 63
1:  movzx   eax, byte ptr [rdi + GB_IO + IO_NR14]
    and     eax, 0x07
    shl     eax, 8
    or      al, byte ptr [rdi + GB_IO + IO_NR13]
    mov     [rdi + GB_CH1_SHADOW_F], ax
    movzx   r8d, byte ptr [rdi + GB_IO + IO_NR10]
    mov     ecx, r8d
    shr     ecx, 4
    and     ecx, 7
    mov     r11d, ecx            # period
    test    ecx, ecx
    jnz     2f
    mov     ecx, 8
2:  mov     edx, r8d
    and     edx, 7               # shift
    test    r11d, r11d
    jnz     21f
    test    edx, edx
    jz      22f
21: or      ecx, 0x80            # sweep_enabled = 1
22: mov     [rdi + GB_CH1_SWEEP_CNT], cl
    # DMG sweep overflow check on trigger when shift > 0
    test    edx, edx
    jz      3f
    test    r8d, 0x08
    jz      23f
    or      byte ptr [rdi + GB_CH1_SWEEP_CNT], 0x40   # negate_used = 1
    jmp     3f
23: mov     ecx, edx
    mov     r9d, eax
    shr     r9d, cl
    add     eax, r9d
    cmp     eax, 2048
    jb      3f
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
3:  mov     byte ptr [rdi + GB_CH1_DUTY_POS], 0
    mov     word ptr [rdi + GB_CH1_TIMER], 0
    ret

.trig_ch2:
    test    r10d, 0x40
    jnz     .t2_no_extlen
    test    dl, 0x40
    jz      .t2_no_extlen
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     .t2_no_extlen
    movzx   eax, byte ptr [rdi + GB_CH2_LEN]
    test    eax, eax
    jz      .t2_no_extlen
    dec     al
    mov     [rdi + GB_CH2_LEN], al
    jnz     .t2_no_extlen
    test    dl, 0x80
    jnz     .t2_no_extlen
    mov     byte ptr [rdi + GB_CH2_ENABLED], 0
.t2_no_extlen:
    test    dl, 0x80
    jz      .apu_w_done
    movzx   ecx, byte ptr [rdi + GB_IO + IO_NR22]
    test    ecx, 0xF8
    jz      .t2_dac_off
    mov     byte ptr [rdi + GB_CH2_ENABLED], 1
    jmp     .t2_dac_ok
.t2_dac_off:
    mov     byte ptr [rdi + GB_CH2_ENABLED], 0
.t2_dac_ok:
    mov     eax, ecx
    shr     eax, 4
    mov     [rdi + GB_CH2_VOL], al
    and     ecx, 0x07
    mov     [rdi + GB_CH2_ENV_CNT], cl
    cmp     byte ptr [rdi + GB_CH2_LEN], 0
    jne     1f
    mov     byte ptr [rdi + GB_CH2_LEN], 64
    test    dl, 0x40
    jz      1f
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     1f
    mov     byte ptr [rdi + GB_CH2_LEN], 63
1:  mov     byte ptr [rdi + GB_CH2_DUTY_POS], 0
    mov     word ptr [rdi + GB_CH2_TIMER], 0
    ret

.trig_ch3:
    test    r10d, 0x40
    jnz     .t3_no_extlen
    test    dl, 0x40
    jz      .t3_no_extlen
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     .t3_no_extlen
    movzx   eax, word ptr [rdi + GB_CH3_LEN]
    test    eax, eax
    jz      .t3_no_extlen
    dec     eax
    mov     [rdi + GB_CH3_LEN], ax
    jnz     .t3_no_extlen
    test    dl, 0x80
    jnz     .t3_no_extlen
    mov     byte ptr [rdi + GB_CH3_ENABLED], 0
.t3_no_extlen:
    test    dl, 0x80
    jz      .apu_w_done
    test    byte ptr [rdi + GB_IO + IO_NR30], 0x80
    jz      .t3_dac_off
    # DMG wave RAM corruption on retrigger while playing
    cmp     byte ptr [rdi + GB_CH3_ENABLED], 0
    je      .t3_no_corrupt
    cmp     word ptr [rdi + GB_CH3_TIMER], 2
    ja      .t3_no_corrupt
    movzx   ecx, byte ptr [rdi + GB_CH3_POS]
    inc     ecx
    and     ecx, 31
    shr     ecx, 1
    cmp     ecx, 4
    jae     .t3_corrupt_4
    movzx   eax, byte ptr [rdi + GB_IO + IO_WAVE + rcx]
    mov     [rdi + GB_IO + IO_WAVE], al
    jmp     .t3_no_corrupt
.t3_corrupt_4:
    and     ecx, 0x0C
    mov     eax, [rdi + GB_IO + IO_WAVE + rcx]
    mov     [rdi + GB_IO + IO_WAVE], eax
.t3_no_corrupt:
    mov     byte ptr [rdi + GB_CH3_ENABLED], 1
    jmp     .t3_dac_ok
.t3_dac_off:
    mov     byte ptr [rdi + GB_CH3_ENABLED], 0
.t3_dac_ok:
    cmp     word ptr [rdi + GB_CH3_LEN], 0
    jne     1f
    mov     word ptr [rdi + GB_CH3_LEN], 256
    test    dl, 0x40
    jz      1f
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     1f
    mov     word ptr [rdi + GB_CH3_LEN], 255
1:  mov     byte ptr [rdi + GB_CH3_POS], 0
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR34]
    and     eax, 0x07
    shl     eax, 8
    or      al, byte ptr [rdi + GB_IO + IO_NR33]
    mov     ecx, 2048
    sub     ecx, eax
    shl     ecx, 1
    add     ecx, 6
    mov     [rdi + GB_CH3_TIMER], cx
    mov     byte ptr [rdi + GB_CH3_ACCESS], 0
    ret

.trig_ch4:
    test    r10d, 0x40
    jnz     .t4_no_extlen
    test    dl, 0x40
    jz      .t4_no_extlen
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     .t4_no_extlen
    movzx   eax, byte ptr [rdi + GB_CH4_LEN]
    test    eax, eax
    jz      .t4_no_extlen
    dec     al
    mov     [rdi + GB_CH4_LEN], al
    jnz     .t4_no_extlen
    test    dl, 0x80
    jnz     .t4_no_extlen
    mov     byte ptr [rdi + GB_CH4_ENABLED], 0
.t4_no_extlen:
    test    dl, 0x80
    jz      .apu_w_done
    movzx   ecx, byte ptr [rdi + GB_IO + IO_NR42]
    test    ecx, 0xF8
    jz      .t4_dac_off
    mov     byte ptr [rdi + GB_CH4_ENABLED], 1
    jmp     .t4_dac_ok
.t4_dac_off:
    mov     byte ptr [rdi + GB_CH4_ENABLED], 0
.t4_dac_ok:
    mov     eax, ecx
    shr     eax, 4
    mov     [rdi + GB_CH4_VOL], al
    and     ecx, 0x07
    mov     [rdi + GB_CH4_ENV_CNT], cl
    cmp     byte ptr [rdi + GB_CH4_LEN], 0
    jne     1f
    mov     byte ptr [rdi + GB_CH4_LEN], 64
    test    dl, 0x40
    jz      1f
    test    byte ptr [rdi + GB_APU_FS_STEP], 1
    jnz     1f
    mov     byte ptr [rdi + GB_CH4_LEN], 63
1:  mov     word ptr [rdi + GB_CH4_LFSR], 0x7FFF
    mov     word ptr [rdi + GB_CH4_TIMER], 0
    ret

.check_power:
    test    dl, 0x80
    jnz     .apu_w_on
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
    mov     byte ptr [rdi + GB_CH2_ENABLED], 0
    mov     byte ptr [rdi + GB_CH3_ENABLED], 0
    mov     byte ptr [rdi + GB_CH4_ENABLED], 0
    # Zero NR10..NR51 when powered off (preserve wave RAM 0xFF30..0xFF3F)
    mov     ecx, IO_NR10
.pwr_zero_loop:
    mov     byte ptr [rdi + GB_IO + rcx], 0
    inc     ecx
    cmp     ecx, IO_NR52
    jb      .pwr_zero_loop
    mov     byte ptr [rdi + GB_IO + IO_NR52], 0x00
    mov     byte ptr [rdi + GB_APU_FS_STEP], 7
    ret
.apu_w_on:
    test    byte ptr [rdi + GB_IO + IO_NR52], 0x80
    jnz     .apu_w_done
    mov     byte ptr [rdi + GB_IO + IO_NR52], 0x80
    mov     al, 7
    test    word ptr [rdi + GB_SYS_COUNTER], 0x1000
    jz      1f
    xor     eax, eax
1:  mov     [rdi + GB_APU_FS_STEP], al
    mov     byte ptr [rdi + GB_CH3_POS], 0
.apu_w_done:
    ret

# Input: rdi = gb*, eax = IO offset (0x10..0x2F)
# Output: eax = masked byte read
apu_read_io:
    cmp     eax, IO_WAVE
    jae     .read_wave
    cmp     eax, IO_NR52
    je      .read_nr52
    ja      .read_apu_ff
    movzx   ecx, byte ptr [rdi + GB_IO + rax]
    sub     eax, IO_NR10
    lea     r8, [rip + apu_read_masks]
    movzx   edx, byte ptr [r8 + rax]
    mov     eax, ecx
    or      eax, edx
    ret
.read_nr52:
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR52]
    and     eax, 0x80
    or      eax, 0x70
    cmp     byte ptr [rdi + GB_CH1_ENABLED], 0
    je      1f
    or      eax, 0x01
1:  cmp     byte ptr [rdi + GB_CH2_ENABLED], 0
    je      2f
    or      eax, 0x02
2:  cmp     byte ptr [rdi + GB_CH3_ENABLED], 0
    je      3f
    or      eax, 0x04
3:  cmp     byte ptr [rdi + GB_CH4_ENABLED], 0
    je      4f
    or      eax, 0x08
4:  ret
.write_wave:
    cmp     byte ptr [rdi + GB_CH3_ENABLED], 0
    je      .ww_direct
    cmp     byte ptr [rdi + GB_CH3_ACCESS], 0
    je      .ww_ignore
    movzx   ecx, byte ptr [rdi + GB_CH3_POS]
    shr     ecx, 1
    mov     [rdi + GB_IO + IO_WAVE + rcx], dl
.ww_ignore:
    ret
.ww_direct:
    mov     [rdi + GB_IO + rax], dl
    ret

.read_wave:
    cmp     byte ptr [rdi + GB_CH3_ENABLED], 0
    je      .rw_direct
    cmp     byte ptr [rdi + GB_CH3_ACCESS], 0
    je      .read_apu_ff
    movzx   ecx, byte ptr [rdi + GB_CH3_POS]
    shr     ecx, 1
    movzx   eax, byte ptr [rdi + GB_IO + IO_WAVE + rcx]
    ret
.rw_direct:
    movzx   eax, byte ptr [rdi + GB_IO + rax]
    ret

.read_apu_ff:
    mov     eax, 0xFF
    ret

# Length counter tick (frame sequencer steps 0, 2, 4, 6)
tick_lengths:
    # Ch1
    test    byte ptr [rdi + GB_IO + IO_NR14], 0x40
    jz      .len_ch2
    movzx   eax, byte ptr [rdi + GB_CH1_LEN]
    test    eax, eax
    jz      .len_ch2
    dec     al
    mov     [rdi + GB_CH1_LEN], al
    jnz     .len_ch2
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
.len_ch2:
    test    byte ptr [rdi + GB_IO + IO_NR24], 0x40
    jz      .len_ch3
    movzx   eax, byte ptr [rdi + GB_CH2_LEN]
    test    eax, eax
    jz      .len_ch3
    dec     al
    mov     [rdi + GB_CH2_LEN], al
    jnz     .len_ch3
    mov     byte ptr [rdi + GB_CH2_ENABLED], 0
.len_ch3:
    test    byte ptr [rdi + GB_IO + IO_NR34], 0x40
    jz      .len_ch4
    movzx   eax, word ptr [rdi + GB_CH3_LEN]
    test    eax, eax
    jz      .len_ch4
    dec     eax
    mov     [rdi + GB_CH3_LEN], ax
    jnz     .len_ch4
    mov     byte ptr [rdi + GB_CH3_ENABLED], 0
.len_ch4:
    test    byte ptr [rdi + GB_IO + IO_NR44], 0x40
    jz      .len_done
    movzx   eax, byte ptr [rdi + GB_CH4_LEN]
    test    eax, eax
    jz      .len_done
    dec     al
    mov     [rdi + GB_CH4_LEN], al
    jnz     .len_done
    mov     byte ptr [rdi + GB_CH4_ENABLED], 0
.len_done:
    ret

# Channel 1 frequency sweep tick (frame sequencer steps 2, 6)
tick_ch1_sweep:
    cmp     byte ptr [rdi + GB_CH1_ENABLED], 0
    je      .sw_done
    movzx   eax, byte ptr [rdi + GB_CH1_SWEEP_CNT]
    mov     r11d, eax
    and     r11d, 0xC0                         # preserve enabled (0x80) and negate_used (0x40)
    and     eax, 0x1F                          # timer counter 0..8
    test    eax, eax
    jz      .sw_reload
    dec     al
    jnz     .sw_store
.sw_reload:
    movzx   r8d, byte ptr [rdi + GB_IO + IO_NR10]
    mov     r9d, r8d
    shr     r9d, 4
    and     r9d, 7                             # sweep pace
    mov     r10d, r9d
    test    r10d, r10d
    jnz     1f
    mov     r10d, 8
1:  or      r10d, r11d
    mov     [rdi + GB_CH1_SWEEP_CNT], r10b
    test    r11d, 0x80                         # sweep_enabled?
    jz      .sw_done
    test    r9d, r9d
    jz      .sw_done

    mov     ecx, r8d
    and     ecx, 7                             # sweep shift
    movzx   eax, word ptr [rdi + GB_CH1_SHADOW_F]
    mov     edx, eax
    shr     edx, cl
    test    r8d, 0x08
    jnz     .sw_sub
    add     eax, edx
    cmp     eax, 2048
    jae     .sw_overflow
    jmp     .sw_apply
.sw_sub:
    or      byte ptr [rdi + GB_CH1_SWEEP_CNT], 0x40
    sub     eax, edx
    jns     .sw_apply
    xor     eax, eax
.sw_apply:
    test    ecx, ecx
    jz      .sw_done
    mov     [rdi + GB_CH1_SHADOW_F], ax
    mov     [rdi + GB_IO + IO_NR13], al
    mov     r11d, eax
    shr     eax, 8
    and     eax, 7
    movzx   edx, byte ptr [rdi + GB_IO + IO_NR14]
    and     edx, 0xF8
    or      edx, eax
    mov     [rdi + GB_IO + IO_NR14], dl
    # Second overflow check (DMG hardware quirk)
    test    r8d, 0x08
    jnz     .sw_sub2
    mov     edx, r11d
    shr     edx, cl
    add     r11d, edx
    cmp     r11d, 2048
    jae     .sw_overflow
    ret
.sw_sub2:
    or      byte ptr [rdi + GB_CH1_SWEEP_CNT], 0x40
    ret
.sw_overflow:
    mov     byte ptr [rdi + GB_CH1_ENABLED], 0
    ret
.sw_store:
    or      eax, r11d
    mov     [rdi + GB_CH1_SWEEP_CNT], al
.sw_done:
    ret

tick_envelope:
    movzx   r8d, byte ptr [rdi + GB_IO + rcx]
    mov     r9d, r8d
    and     r9d, 0x07
    test    r9d, r9d
    jz      .env_done
    movzx   eax, byte ptr [rdi + rdx]
    dec     al
    jnz     .env_store
    mov     [rdi + rdx], r9b
    movzx   eax, byte ptr [rdi + rsi]
    test    r8d, 0x08
    jz      .env_dec
    cmp     al, 15
    jae     .env_done
    inc     al
    mov     [rdi + rsi], al
    ret
.env_dec:
    test    al, al
    jz      .env_done
    dec     al
    mov     [rdi + rsi], al
    ret
.env_store:
    mov     [rdi + rdx], al
.env_done:
    ret

apu_mix_sample:
    movzx   ecx, word ptr [rdi + GB_APU_BUF_COUNT]
    cmp     ecx, DMG_AUDIO_MAX_SAMPLES
    jae     .mix_done

    xor     r8d, r8d
    movzx   r10d, byte ptr [rdi + GB_IO + IO_NR51] # panning bits

    # Channel 1 (enable bit 0 or 4)
    cmp     byte ptr [rdi + GB_CH1_ENABLED], 0
    je      .mix_ch2
    test    r10d, 0x11
    jz      .mix_ch2
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR11]
    shr     eax, 6
    shl     eax, 3
    movzx   edx, byte ptr [rdi + GB_CH1_DUTY_POS]
    add     eax, edx
    lea     r9, [rip + duty_tbl]
    movzx   eax, byte ptr [r9 + rax]
    movzx   edx, byte ptr [rdi + GB_CH1_VOL]
    test    eax, eax
    jz      1f
    add     r8d, edx
    jmp     .mix_ch2
1:
    sub     r8d, edx

.mix_ch2:
    cmp     byte ptr [rdi + GB_CH2_ENABLED], 0
    je      .mix_ch3
    test    r10d, 0x22
    jz      .mix_ch3
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR21]
    shr     eax, 6
    shl     eax, 3
    movzx   edx, byte ptr [rdi + GB_CH2_DUTY_POS]
    add     eax, edx
    lea     r9, [rip + duty_tbl]
    movzx   eax, byte ptr [r9 + rax]
    movzx   edx, byte ptr [rdi + GB_CH2_VOL]
    test    eax, eax
    jz      1f
    add     r8d, edx
    jmp     .mix_ch3
1:
    sub     r8d, edx

.mix_ch3:
    cmp     byte ptr [rdi + GB_CH3_ENABLED], 0
    je      .mix_ch4
    test    r10d, 0x44
    jz      .mix_ch4
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR32]
    shr     eax, 5
    and     eax, 3
    test    eax, eax
    jz      .mix_ch4
    dec     eax
    push    rcx
    mov     ecx, eax
    movzx   edx, byte ptr [rdi + GB_CH3_POS]
    mov     eax, edx
    shr     eax, 1
    movzx   eax, byte ptr [rdi + GB_IO + IO_WAVE + rax]
    test    edx, 1
    jnz     1f
    shr     eax, 4
1:
    and     eax, 0x0F
    shr     eax, cl
    sub     eax, 7
    add     r8d, eax
    pop     rcx

.mix_ch4:
    cmp     byte ptr [rdi + GB_CH4_ENABLED], 0
    je      .mix_write
    test    r10d, 0x88
    jz      .mix_write
    movzx   eax, word ptr [rdi + GB_CH4_LFSR]
    and     eax, 1
    movzx   edx, byte ptr [rdi + GB_CH4_VOL]
    test    eax, eax
    jz      1f
    sub     r8d, edx
    jmp     .mix_write
1:
    add     r8d, edx

.mix_write:
    # Apply master volume from NR50 (average left/right + 1, range 1..8)
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR50]
    mov     edx, eax
    and     edx, 7
    shr     eax, 4
    and     eax, 7
    add     eax, edx
    shr     eax, 1
    inc     eax                                # 1..8
    imul    r8d, eax
    imul    r8d, r8d, 48                       # max ~ +-23040
    mov     [rdi + GB_AUDIO_BUF + rcx * 2], r8w
    inc     ecx
    mov     [rdi + GB_APU_BUF_COUNT], cx
.mix_done:
    ret

apu_step:
    test    byte ptr [rdi + GB_IO + IO_NR52], 0x80
    jnz     .apu_is_on
    # Frame sequencer clock (512 Hz = mod 8192) runs continuously from DIV even when APU is off
    movzx   eax, word ptr [rdi + GB_APU_FS_COUNTER]
    add     eax, esi
    and     eax, (DMG_APU_FS_PERIOD - 1)
    mov     [rdi + GB_APU_FS_COUNTER], ax
    ret
.apu_is_on:

    push    rbx
    mov     ebx, esi

    # Channel 1 timer
    cmp     byte ptr [rdi + GB_CH1_ENABLED], 0
    je      .step_ch2
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR14]
    and     eax, 0x07
    shl     eax, 8
    or      al, byte ptr [rdi + GB_IO + IO_NR13]
    mov     ecx, 2048
    sub     ecx, eax
    shl     ecx, 2
    movzx   eax, word ptr [rdi + GB_CH1_TIMER]
    add     eax, ebx
    cmp     eax, ecx
    jb      1f
    sub     eax, ecx
    movzx   edx, byte ptr [rdi + GB_CH1_DUTY_POS]
    inc     edx
    and     edx, 7
    mov     [rdi + GB_CH1_DUTY_POS], dl
1:
    mov     [rdi + GB_CH1_TIMER], ax

.step_ch2:
    cmp     byte ptr [rdi + GB_CH2_ENABLED], 0
    je      .step_ch3
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR24]
    and     eax, 0x07
    shl     eax, 8
    or      al, byte ptr [rdi + GB_IO + IO_NR23]
    mov     ecx, 2048
    sub     ecx, eax
    shl     ecx, 2
    movzx   eax, word ptr [rdi + GB_CH2_TIMER]
    add     eax, ebx
    cmp     eax, ecx
    jb      1f
    sub     eax, ecx
    movzx   edx, byte ptr [rdi + GB_CH2_DUTY_POS]
    inc     edx
    and     edx, 7
    mov     [rdi + GB_CH2_DUTY_POS], dl
1:
    mov     [rdi + GB_CH2_TIMER], ax

.step_ch3:
    cmp     byte ptr [rdi + GB_CH3_ENABLED], 0
    je      .step_ch4
    push    rbx
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR34]
    and     eax, 0x07
    shl     eax, 8
    or      al, byte ptr [rdi + GB_IO + IO_NR33]
    mov     ecx, 2048
    sub     ecx, eax
    shl     ecx, 1
    # Decay existing wave RAM access window
    movzx   edx, byte ptr [rdi + GB_CH3_ACCESS]
    test    edx, edx
    jz      2f
    sub     edx, ebx
    jns     3f
    xor     edx, edx
3:  mov     [rdi + GB_CH3_ACCESS], dl
2:
    movzx   eax, word ptr [rdi + GB_CH3_TIMER]
    test    eax, eax
    jnz     .ch3_loop
    mov     eax, ecx
.ch3_loop:
    cmp     ebx, eax
    jb      .ch3_sub
    sub     ebx, eax
    mov     eax, ecx
    movzx   edx, byte ptr [rdi + GB_CH3_POS]
    inc     edx
    and     edx, 31
    mov     [rdi + GB_CH3_POS], dl
    cmp     ebx, 2
    jae     .ch3_loop
    mov     edx, 2
    sub     edx, ebx
    mov     [rdi + GB_CH3_ACCESS], dl
    jmp     .ch3_loop
.ch3_sub:
    sub     eax, ebx
    mov     [rdi + GB_CH3_TIMER], ax
    pop     rbx

.step_ch4:
    cmp     byte ptr [rdi + GB_CH4_ENABLED], 0
    je      .step_fs
    movzx   eax, byte ptr [rdi + GB_IO + IO_NR43]
    mov     edx, eax
    and     edx, 7
    lea     r9, [rip + noise_div_tbl]
    movzx   ecx, word ptr [r9 + rdx * 2]
    shr     eax, 4
    push    rcx
    mov     ecx, eax
    pop     rax
    shl     eax, cl
    mov     ecx, eax
    movzx   eax, word ptr [rdi + GB_CH4_TIMER]
    add     eax, ebx
    cmp     eax, ecx
    jb      1f
    sub     eax, ecx
    movzx   edx, word ptr [rdi + GB_CH4_LFSR]
    mov     r8d, edx
    shr     r8d, 1
    xor     r8d, edx
    and     r8d, 1
    shr     edx, 1
    mov     r9d, r8d
    shl     r9d, 14
    or      edx, r9d
    test    byte ptr [rdi + GB_IO + IO_NR43], 0x08
    jz      2f
    and     edx, ~(1 << 6)
    shl     r8d, 6
    or      edx, r8d
2:
    mov     [rdi + GB_CH4_LFSR], dx
1:
    mov     [rdi + GB_CH4_TIMER], ax

.step_fs:
    # Frame sequencer is now clocked by DIV-APU (SYS_COUNTER bit 12 falling edge) in timer.s

    movzx   eax, word ptr [rdi + GB_APU_SAMP_CNT]
    add     eax, ebx
.samp_loop:
    cmp     eax, DMG_SAMPLE_PERIOD
    jb      .samp_store
    sub     eax, DMG_SAMPLE_PERIOD
    push    rax
    call    apu_mix_sample
    pop     rax
    jmp     .samp_loop
.samp_store:
    mov     [rdi + GB_APU_SAMP_CNT], ax

    pop     rbx
.apu_done:
    ret

# void apu_clock_fs(MiloGB *gb [rdi]) - called on SYS_COUNTER bit 12 falling edge
apu_clock_fs:
    test    byte ptr [rdi + GB_IO + IO_NR52], 0x80
    jz      .acf_done
    movzx   ecx, byte ptr [rdi + GB_APU_FS_STEP]
    inc     ecx
    and     ecx, 7
    mov     [rdi + GB_APU_FS_STEP], cl
    push    rcx
    # Length counters on even steps (0,2,4,6)
    test    ecx, 1
    jnz     .acf_no_len
    call    tick_lengths
.acf_no_len:
    pop     rcx
    push    rcx
    # Sweep on steps 2, 6
    cmp     ecx, 2
    je      .acf_do_sweep
    cmp     ecx, 6
    je      .acf_do_sweep
    jmp     .acf_no_sweep
.acf_do_sweep:
    call    tick_ch1_sweep
.acf_no_sweep:
    pop     rcx
    # Volume envelopes on step 7
    cmp     ecx, 7
    jne     .acf_done
    mov     esi, GB_CH1_VOL
    mov     edx, GB_CH1_ENV_CNT
    mov     ecx, IO_NR12
    call    tick_envelope
    mov     esi, GB_CH2_VOL
    mov     edx, GB_CH2_ENV_CNT
    mov     ecx, IO_NR22
    call    tick_envelope
    mov     esi, GB_CH4_VOL
    mov     edx, GB_CH4_ENV_CNT
    mov     ecx, IO_NR42
    call    tick_envelope
.acf_done:
    ret
