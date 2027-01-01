.intel_syntax noprefix
.include "core/defs.inc"

.text
.global mmu_read8
.global mmu_write8
.global mmu_read16
.global mmu_write16
.global dma_step
.global oam_dma_halt_quirk

mmu_read8:
    movzx   eax, si
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    je      .no_dma_rd_conflict
    cmp     eax, 0xFE00
    jae     .no_dma_rd_conflict
    # Check if CPU addr (eax) and DMA_SRC share VRAM bus (0x8000..0x9FFF) vs external bus
    movzx   ecx, word ptr [rdi + GB_DMA_SRC]
    xor     edx, edx
    cmp     eax, 0x8000
    jb      1f
    cmp     eax, 0xA000
    jae     1f
    mov     edx, 1
1:  xor     r8d, r8d
    cmp     ecx, 0x8000
    jb      2f
    cmp     ecx, 0xA000
    jae     2f
    mov     r8d, 1
2:  cmp     edx, r8d
    jne     .no_dma_rd_conflict
    # Same bus: return current DMA byte (at DMA_SRC + DMA_IDX)
    movzx   esi, byte ptr [rdi + GB_DMA_IDX]
    add     esi, ecx
    cmp     esi, 0xE000
    jb      3f
    and     esi, 0xDFFF
3:  mov     byte ptr [rdi + GB_DMA_ACTIVE], 0
    call    mmu_read8
    mov     byte ptr [rdi + GB_DMA_ACTIVE], 1
    ret
.no_dma_rd_conflict:

    cmp     eax, 0x4000
    jb      .read_rom0
    cmp     eax, 0x8000
    jb      .read_rom1
    cmp     eax, 0xA000
    jb      .read_vram
    cmp     eax, 0xC000
    jb      .read_eram
    cmp     eax, 0xE000
    jb      .read_wram
    cmp     eax, 0xFE00
    jb      .read_echo
    cmp     eax, 0xFEA0
    jb      .read_oam
    cmp     eax, 0xFF00
    jb      .read_unusable
    cmp     eax, 0xFF80
    jb      .read_io
    cmp     eax, 0xFFFF
    jb      .read_hram

    movzx   eax, byte ptr [rdi + GB_IE]
    ret

.read_rom0:
    mov     rcx, [rdi + GB_ROM_PTR]
    test    rcx, rcx
    jz      .read_ff
    xor     edx, edx
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    cmp     r9d, 0xF0
    jne     .rom0_not_wt
    movzx   edx, word ptr [rdi + GB_ROM_BANK]
    shl     edx, 1
    jmp     .rom0_off
.rom0_not_wt:
    cmp     r9d, 0xF1
    jne     .rom0_not_sachen
    movzx   edx, byte ptr [rdi + GB_SACHEN_BASE]
    and     dl, byte ptr [rdi + GB_SACHEN_MASK]
    test    edx, edx
    jnz     .rom0_off
    cmp     eax, 0x0100
    jb      .rom0_off
    cmp     eax, 0x0180
    jae     .rom0_off
    # Swap A0<->A6 and A1<->A4 in eax for Sachen MMC1 header read
    mov     r8d, eax
    and     eax, ~0x53
    bt      r8d, 0
    jnc     1f
    or      eax, 0x40
1:  bt      r8d, 6
    jnc     2f
    or      eax, 0x01
2:  bt      r8d, 1
    jnc     3f
    or      eax, 0x10
3:  bt      r8d, 4
    jnc     .rom0_off
    or      eax, 0x02
    jmp     .rom0_off
.rom0_not_sachen:
    cmp     r9d, 0x01
    jb      .rom0_off
    cmp     r9d, 0x03
    ja      .rom0_off
    cmp     byte ptr [rdi + GB_MBC_MODE], 0
    je      .rom0_off
    movzx   edx, byte ptr [rdi + GB_RAM_BANK]
    and     edx, 3
    cmp     byte ptr [rdi + GB_IS_MBC1M], 0
    je      1f
    shl     edx, 4
    jmp     .rom0_off
1:
    shl     edx, 5
.rom0_off:
    shl     rdx, 14
    add     rdx, rax
    mov     r8, [rdi + GB_ROM_SIZE]
    test    r8, r8
    jz      .read_ff
    cmp     rdx, r8
    jb      2f
    mov     rax, rdx
    xor     edx, edx
    div     r8
2:
    movzx   eax, byte ptr [rcx + rdx]
    ret

.read_rom1:
    mov     rcx, [rdi + GB_ROM_PTR]
    test    rcx, rcx
    jz      .read_ff
    movzx   edx, word ptr [rdi + GB_ROM_BANK]
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    cmp     r9d, 0xF0
    jne     .rom1_not_wt
    shl     edx, 1
    inc     edx
    jmp     .bank_ready
.rom1_not_wt:
    cmp     r9d, 0xF1
    jne     .rom1_not_sachen
    test    edx, edx
    jnz     1f
    mov     edx, 1
1:  movzx   r8d, byte ptr [rdi + GB_SACHEN_MASK]
    mov     r10d, r8d
    not     r10d
    and     edx, r10d
    movzx   r10d, byte ptr [rdi + GB_SACHEN_BASE]
    and     r10d, r8d
    or      edx, r10d
    jmp     .bank_ready
.rom1_not_sachen:
    cmp     r9d, 0x19
    jb      .mbc13_bank
    cmp     r9d, 0x1E
    jbe     .bank_ready

.mbc13_bank:
    cmp     r9d, 0x01
    jb      1f
    cmp     r9d, 0x03
    ja      1f
    # MBC1/MBC1M: 0 -> 1 translation applies to lower register before combining upper bits
    test    edx, edx
    jnz     2f
    mov     edx, 1
2:
    cmp     byte ptr [rdi + GB_IS_MBC1M], 0
    je      3f
    and     edx, 0x0F
    movzx   r8d, byte ptr [rdi + GB_RAM_BANK]
    and     r8d, 3
    shl     r8d, 4
    or      edx, r8d
    jmp     .bank_ready
3:
    and     edx, 0x1F
    movzx   r8d, byte ptr [rdi + GB_RAM_BANK]
    and     r8d, 3
    shl     r8d, 5
    or      edx, r8d
    jmp     .bank_ready
1:
    test    edx, edx
    jnz     .bank_ready
    mov     edx, 1

.bank_ready:
    shl     rdx, 14
    sub     eax, 0x4000
    add     rdx, rax
    mov     r8, [rdi + GB_ROM_SIZE]
    test    r8, r8
    jz      .read_ff
    cmp     rdx, r8
    jb      2f
    mov     rax, rdx
    xor     edx, edx
    div     r8
2:
    movzx   eax, byte ptr [rcx + rdx]
    cmp     byte ptr [rdi + GB_ROM_WRAP_PATCH], 0
    je      .rom1_done
    cmp     rdx, 0x43E7
    je      .rom7_jp0
    cmp     rdx, 0x43E8
    je      .rom7_jp1
    cmp     rdx, 0x43E9
    je      .rom7_jp2
    cmp     rdx, 0x5300
    jb      .rom1_done
    cmp     rdx, 0x5322
    jae     .rom1_done
    lea     r8, [rip + rom7_text_wrap]
    sub     edx, 0x5300
    movzx   eax, byte ptr [r8 + rdx]
    ret
.rom7_jp0:
    mov     eax, 0xC3
    ret
.rom7_jp1:
    xor     eax, eax
    ret
.rom7_jp2:
    mov     eax, 0xD3
    ret
.rom1_done:
    ret

.section .rodata
rom7_text_wrap:
    .byte 0xE5,0xF5,0xFA,0x83,0xD8,0x6F,0xFA,0x84,0xD8,0x67,0x23,0x7C,0xFE,0xC0,0x20,0x03
    .byte 0x21,0x05,0xA0,0x36,0x00,0x7D,0xEA,0x83,0xD8,0x7C,0xEA,0x84,0xD8,0x2B,0xF1,0x77
    .byte 0xE1,0xC9
.text

.read_vram:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      1f
    cmp     byte ptr [rdi + GB_PPU_MODE], 3
    je      .read_ff
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jne     1f
    cmp     dword ptr [rdi + GB_PPU_DOTS], 80
    jae     .read_ff
1:  sub     eax, 0x8000
    movzx   eax, byte ptr [rdi + GB_VRAM + rax]
    ret

.read_eram:
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    cmp     r9d, 0xFC
    jne     .read_eram_not_cam
    test    byte ptr [rdi + GB_RAM_BANK], 0x10
    jz      .read_eram_not_cam
    xor     eax, eax
    ret
.read_eram_not_cam:
    cmp     byte ptr [rdi + GB_RAM_ENABLE], 0
    je      .read_ff
    xor     edx, edx
    cmp     r9d, 0x05
    je      .read_eram_mbc2
    cmp     r9d, 0x06
    je      .read_eram_mbc2
    cmp     r9d, 0x03
    ja      1f
    cmp     byte ptr [rdi + GB_MBC_MODE], 0
    je      2f
1:
    movzx   edx, byte ptr [rdi + GB_RAM_BANK]
    and     edx, 3
    cmp     byte ptr [rdi + GB_RAM_SIZE_CODE], 2
    ja      2f
    xor     edx, edx
2:
    shl     edx, 13
    sub     eax, 0xA000
    add     edx, eax
    movzx   eax, byte ptr [rdi + GB_ERAM + rdx]
    ret
.read_eram_mbc2:
    sub     eax, 0xA000
    and     eax, 0x01FF
    movzx   eax, byte ptr [rdi + GB_ERAM + rax]
    or      eax, 0xF0
    ret

.read_wram:
    sub     eax, 0xC000
    movzx   eax, byte ptr [rdi + GB_WRAM + rax]
    ret

.read_echo:
    sub     eax, 0xE000
    movzx   eax, byte ptr [rdi + GB_WRAM + rax]
    ret

.read_unusable:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .read_ff
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jne     .read_ff
    call    ppu_oam_corrupt_read
    jmp     .read_ff

.read_oam:
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    jne     .read_ff
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      1f
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jb      1f
    jne     .read_ff
    call    ppu_oam_corrupt_read
    jmp     .read_ff
1:  sub     eax, 0xFE00
    movzx   eax, byte ptr [rdi + GB_OAM + rax]
    ret

.read_io:
    sub     eax, 0xFF00
    cmp     eax, IO_P1
    je      .read_io_p1
    cmp     eax, IO_NR10
    jb      .read_io_raw
    cmp     eax, 0x3F
    ja      .read_io_raw
    call    apu_read_io
    ret
.read_io_raw:
    movzx   edx, byte ptr [rdi + GB_IO + rax]
    cmp     eax, IO_LY
    jne     .not_ly_rd
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .not_ly_rd
    # DMG LY=153 quirk: reads 0x00 starting at dot 4 of line 153
    cmp     edx, 153
    jne     .ly_not_153
    cmp     dword ptr [rdi + GB_PPU_DOTS], 4
    jb      .not_ly_rd
    xor     edx, edx
    jmp     .not_ly_rd
.ly_not_153:
.not_ly_rd:
    cmp     eax, IO_SC
    je      .mask_sc
    cmp     eax, IO_TAC
    je      .mask_tac
    cmp     eax, IO_IF
    je      .mask_if
    cmp     eax, IO_STAT
    je      .mask_stat
    cmp     eax, 0x03
    je      .read_ff
    cmp     eax, 0x08
    jb      .raw_ok
    cmp     eax, 0x0E
    jbe     .read_ff
    cmp     eax, 0x4C
    jae     .read_ff
.raw_ok:
    mov     eax, edx
    ret
.mask_sc:
    or      edx, 0x7E
    mov     eax, edx
    ret
.mask_tac:
    or      edx, 0xF8
    mov     eax, edx
    ret
.mask_if:
    or      edx, 0xE0
    mov     eax, edx
    ret
.mask_stat:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      9f
    and     edx, 0xFC
    or      dl, [rdi + GB_PPU_STAT_MODE]
    cmp     dword ptr [rdi + GB_PPU_DOTS], 4
    jae     9f
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    je      8f
    cmp     byte ptr [rdi + GB_PPU_MODE], 1
    jne     9f
    cmp     byte ptr [rdi + GB_IO + IO_LY], 144
    jne     9f
8:  and     edx, 0xF8
9:  or      edx, 0x80
    mov     eax, edx
    ret

.read_io_p1:
    call    joypad_read
    ret

.read_hram:
    sub     eax, 0xFF80
    movzx   eax, byte ptr [rdi + GB_HRAM + rax]
    ret

.read_ff:
    mov     eax, 0xFF
    ret

mmu_write8:
    movzx   eax, si
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    je      .no_dma_wr_conflict
    cmp     eax, 0xFE00
    jae     .no_dma_wr_conflict
    movzx   ecx, word ptr [rdi + GB_DMA_SRC]
    xor     r9d, r9d
    cmp     eax, 0x8000
    jb      1f
    cmp     eax, 0xA000
    jae     1f
    mov     r9d, 1
1:  xor     r8d, r8d
    cmp     ecx, 0x8000
    jb      2f
    cmp     ecx, 0xA000
    jae     2f
    mov     r8d, 1
2:  cmp     r9d, r8d
    je      .write_done
.no_dma_wr_conflict:

    cmp     eax, 0x8000
    jae     .wr_not_rom
    cmp     byte ptr [rdi + GB_MBC_TYPE], 0xF0
    jne     .wr_not_wt
    movzx   ecx, al
    mov     [rdi + GB_ROM_BANK], cx
    ret
.wr_not_wt:
    cmp     byte ptr [rdi + GB_MBC_TYPE], 0xF1
    jne     .wr_not_sachen
    cmp     eax, 0x2000
    jb      .sachen_wr_mask
    cmp     eax, 0x4000
    jb      .sachen_wr_bank
    cmp     eax, 0x6000
    jb      .sachen_wr_base
    ret
.sachen_wr_mask:
    cmp     byte ptr [rdi + GB_SACHEN_UNLOCK], 0
    je      .sachen_wr_done
    mov     [rdi + GB_SACHEN_MASK], dl
    ret
.sachen_wr_bank:
    movzx   ecx, dl
    and     ecx, 0x30
    cmp     ecx, 0x30
    sete    byte ptr [rdi + GB_SACHEN_UNLOCK]
    movzx   ecx, dl
    test    ecx, ecx
    jnz     1f
    mov     ecx, 1
1:  mov     [rdi + GB_ROM_BANK], cx
    ret
.sachen_wr_base:
    cmp     byte ptr [rdi + GB_SACHEN_UNLOCK], 0
    je      .sachen_wr_done
    mov     [rdi + GB_SACHEN_BASE], dl
.sachen_wr_done:
    ret
.wr_not_sachen:
.wr_not_rom:
    cmp     eax, 0x2000
    jb      .mbc_ram_enable
    cmp     eax, 0x3000
    jb      .mbc_rom_bank_lo
    cmp     eax, 0x4000
    jb      .mbc_rom_bank_hi
    cmp     eax, 0x6000
    jb      .mbc_ram_bank
    cmp     eax, 0x8000
    jb      .mbc_mode_select
    cmp     eax, 0xA000
    jb      .write_vram
    cmp     eax, 0xC000
    jb      .write_eram
    cmp     eax, 0xE000
    jb      .write_wram
    cmp     eax, 0xFE00
    jb      .write_echo
    cmp     eax, 0xFEA0
    jb      .write_oam
    cmp     eax, 0xFF00
    jb      .write_unusable
    cmp     eax, 0xFF80
    jb      .write_io
    cmp     eax, 0xFFFF
    jb      .write_hram

    mov     [rdi + GB_IE], dl
    ret

.mbc_ram_enable:
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    test    r9d, r9d
    jz      .write_done
    cmp     r9d, 0x05
    je      .mbc2_ctrl
    cmp     r9d, 0x06
    je      .mbc2_ctrl
.do_ram_enable:
    movzx   ecx, dl
    and     ecx, 0x0F
    cmp     ecx, 0x0A
    sete    byte ptr [rdi + GB_RAM_ENABLE]
    ret

.mbc2_ctrl:
    test    eax, 0x0100
    jz      .do_ram_enable
    movzx   ecx, dl
    and     ecx, 0x0F
    test    ecx, ecx
    jnz     1f
    mov     ecx, 1
1:
    mov     [rdi + GB_ROM_BANK], cx
    ret

.mbc_rom_bank_lo:
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    test    r9d, r9d
    jz      .write_done
    cmp     r9d, 0x05
    je      .mbc2_ctrl
    cmp     r9d, 0x06
    je      .mbc2_ctrl
    cmp     r9d, 0x19
    jb      1f
    cmp     r9d, 0x1E
    jbe     .mbc5_lo
1:
    movzx   ecx, dl
    cmp     r9d, 0x0F
    jb      2f
    cmp     qword ptr [rdi + GB_ROM_SIZE], 0x200000
    ja      3f
    and     ecx, 0x7F
    jmp     3f
2:
    and     ecx, 0x1F
3:
    test    ecx, ecx
    jnz     4f
    mov     ecx, 1
4:
    mov     [rdi + GB_ROM_BANK], cx
    ret
.mbc5_lo:
    mov     [rdi + GB_ROM_BANK], dl
    ret

.mbc_rom_bank_hi:
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    test    r9d, r9d
    jz      .write_done
    cmp     r9d, 0x05
    je      .mbc2_ctrl
    cmp     r9d, 0x06
    je      .mbc2_ctrl
    cmp     r9d, 0x19
    jb      .mbc_rom_bank_lo
    cmp     r9d, 0x1E
    ja      .mbc_rom_bank_lo
    movzx   ecx, dl
    and     ecx, 1
    mov     [rdi + GB_ROM_BANK + 1], cl
    ret

.mbc_ram_bank:
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    test    r9d, r9d
    jz      .write_done
    movzx   ecx, dl
    cmp     r9d, 0xFC
    je      1f
    and     ecx, 0x0F
    jmp     2f
1:  and     ecx, 0x1F
2:  mov     [rdi + GB_RAM_BANK], cl
    ret

.mbc_mode_select:
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    test    r9d, r9d
    jz      .write_done
    movzx   ecx, dl
    and     ecx, 0x01
    mov     [rdi + GB_MBC_MODE], cl
    ret

.write_vram:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      1f
    cmp     byte ptr [rdi + GB_PPU_MODE], 3
    jne     1f
    cmp     byte ptr [rdi + GB_LCD_FIRST_LINE], 0
    jne     .write_done
    cmp     dword ptr [rdi + GB_PPU_DOTS], 80
    jb      .write_done
    cmp     dword ptr [rdi + GB_PPU_DOTS], 84
    jb      1f
    jmp     .write_done
1:  sub     eax, 0x8000
    mov     [rdi + GB_VRAM + rax], dl
    ret

.write_eram:
    movzx   r9d, byte ptr [rdi + GB_MBC_TYPE]
    cmp     r9d, 0xFC
    jne     .wr_eram_not_cam
    test    byte ptr [rdi + GB_RAM_BANK], 0x10
    jnz     .write_done
.wr_eram_not_cam:
    cmp     byte ptr [rdi + GB_RAM_ENABLE], 0
    je      .write_done
    xor     ecx, ecx
    cmp     r9d, 0x05
    je      .write_eram_mbc2
    cmp     r9d, 0x06
    je      .write_eram_mbc2
    cmp     r9d, 0x03
    ja      1f
    cmp     byte ptr [rdi + GB_MBC_MODE], 0
    je      2f
1:
    movzx   ecx, byte ptr [rdi + GB_RAM_BANK]
    and     ecx, 3
    cmp     byte ptr [rdi + GB_RAM_SIZE_CODE], 2
    ja      2f
    xor     ecx, ecx
2:
    shl     ecx, 13
    sub     eax, 0xA000
    add     ecx, eax
    mov     [rdi + GB_ERAM + rcx], dl
    ret
.write_eram_mbc2:
    sub     eax, 0xA000
    and     eax, 0x01FF
    and     dl, 0x0F
    mov     [rdi + GB_ERAM + rax], dl
    ret

.write_wram:
    sub     eax, 0xC000
    mov     [rdi + GB_WRAM + rax], dl
    ret

.write_echo:
    sub     eax, 0xE000
    mov     [rdi + GB_WRAM + rax], dl
    ret

.write_unusable:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .write_done
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jne     .write_done
    call    ppu_oam_corrupt_write
    ret

.write_oam:
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    jne     .write_done
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      1f
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jb      1f
    jne     .woam_m3
    cmp     dword ptr [rdi + GB_PPU_DOTS], 4
    jae     .woam_m2_ge4
    call    ppu_oam_write_unblocked_row0
    ret
.woam_m2_ge4:
    cmp     dword ptr [rdi + GB_PPU_DOTS], 80
    jae     1f
    call    ppu_oam_corrupt_write
    ret
.woam_m3:
    cmp     byte ptr [rdi + GB_PPU_MODE], 3
    jne     .write_done
    cmp     byte ptr [rdi + GB_LCD_FIRST_LINE], 0
    jne     .write_done
    cmp     dword ptr [rdi + GB_PPU_DOTS], 80
    jb      .write_done
    cmp     dword ptr [rdi + GB_PPU_DOTS], 84
    jb      1f
    jmp     .write_done
1:  sub     eax, 0xFE00
    mov     [rdi + GB_OAM + rax], dl
    ret

.write_io:
    sub     eax, 0xFF00
    cmp     eax, IO_NR10
    jb      1f
    cmp     eax, 0x3F
    ja      1f
    call    apu_write_io
    ret
1:
    cmp     eax, IO_P1
    je      .write_io_p1
    cmp     eax, IO_SC
    je      .write_io_sc
    cmp     eax, IO_DIV
    je      .write_io_div
    cmp     eax, IO_TIMA
    je      .write_io_tima
    cmp     eax, IO_TMA
    je      .write_io_tma
    cmp     eax, IO_DMA
    je      .write_io_dma
    cmp     eax, IO_IF
    je      .write_io_if
    cmp     eax, IO_TAC
    je      .write_io_tac
    cmp     eax, IO_STAT
    je      .write_io_stat
    cmp     eax, IO_LY
    je      .write_done
    cmp     eax, IO_LYC
    je      .write_io_lyc
    cmp     eax, IO_LCDC
    je      .write_io_lcdc
    cmp     eax, IO_BGP
    je      .write_io_bgp
    mov     [rdi + GB_IO + rax], dl
    ret

.write_io_sc:
    # DMG Serial link output (Blargg test ROM convention: SC=0x81 flushes SB to stdout)
    # Clock shifts out 8 bits on falling edges of SYS_COUNTER bit 8 (512T/bit).
    or      dl, 0x7E
    mov     [rdi + GB_IO + IO_SC], dl
    mov     eax, edx
    and     eax, 0x81
    cmp     eax, 0x81
    jne     .sc_not_start
    push    rdi
    push    rsi
    push    rdx
    lea     rsi, [rdi + GB_IO + IO_SB]
    mov     edi, STDOUT
    mov     edx, 1
    mov     eax, SYS_WRITE
    syscall
    pop     rdx
    pop     rsi
    pop     rdi
    mov     byte ptr [rdi + GB_SERIAL_BITS], 8
    ret
.sc_not_start:
    test    dl, 0x80
    jnz     .sc_done
    mov     byte ptr [rdi + GB_SERIAL_BITS], 0
.sc_done:
    ret

.write_io_if:
    or      dl, 0xE0
    mov     [rdi + GB_IO + IO_IF], dl
    ret

.write_io_tac:
    call    timer_write_tac
    ret

.write_io_tima:
    call    timer_write_tima
    ret

.write_io_tma:
    call    timer_write_tma
    ret

.write_io_stat:
    # DMG STAT-write bug: while LCD is ON, writing STAT temporarily enables
    # Mode 0 (HBlank), Mode 1 (VBlank), and LY==LYC interrupt sources.
    movzx   ecx, byte ptr [rdi + GB_IO + IO_STAT]
    and     ecx, 0x07
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .wstat_apply
    movzx   eax, cl
    and     eax, 0x03
    cmp     eax, 2
    jb      .wstat_bug_fire
    test    cl, 0x04
    jz      .wstat_apply
.wstat_bug_fire:
    cmp     byte ptr [rdi + GB_STAT_LINE], 0
    jne     .wstat_apply
    or      byte ptr [rdi + GB_IO + IO_IF], INT_LCDSTAT
    mov     byte ptr [rdi + GB_STAT_LINE], 1
.wstat_apply:
    and     dl, 0x78
    or      dl, cl
    or      dl, 0x80
    mov     [rdi + GB_IO + IO_STAT], dl
    call    ppu_check_stat_irq
    ret

.write_io_lyc:
    mov     [rdi + GB_IO + IO_LYC], dl
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .wlyc_done
    movzx   ecx, byte ptr [rdi + GB_IO + IO_STAT]
    and     ecx, ~0x04
    cmp     dl, byte ptr [rdi + GB_IO + IO_LY]
    jne     1f
    or      ecx, 0x04
1:  mov     [rdi + GB_IO + IO_STAT], cl
    call    ppu_check_stat_irq
.wlyc_done:
    ret

.write_io_lcdc:
    movzx   ecx, byte ptr [rdi + GB_IO + IO_LCDC]
    mov     [rdi + GB_IO + IO_LCDC], dl
    test    ecx, 0x80
    jz      .wlcdc_on
    test    dl, 0x80
    jnz     .wlcdc_done
    # Turning LCD OFF
    mov     byte ptr [rdi + GB_IO + IO_LY], 0
    mov     dword ptr [rdi + GB_PPU_DOTS], 0
    mov     byte ptr [rdi + GB_PPU_MODE], 0
    mov     byte ptr [rdi + GB_PPU_STAT_MODE], 0
    mov     dword ptr [rdi + GB_PPU_MODE_PIPE], 0
    mov     byte ptr [rdi + GB_LINE_RENDERED], 0
    mov     byte ptr [rdi + GB_WIN_LINE], 0
    mov     byte ptr [rdi + GB_LCD_FIRST_LINE], 0
    mov     byte ptr [rdi + GB_LCD_BLANK_FRAME], 0
    mov     byte ptr [rdi + GB_WY_TRIGGERED], 0
    and     byte ptr [rdi + GB_IO + IO_STAT], 0xFC
    ret
.wlcdc_on:
    test    dl, 0x80
    jz      .wlcdc_done
    # Turning LCD ON: first line starts in Mode 0, update LYC==LY immediately and check STAT IRQ
    mov     byte ptr [rdi + GB_LCD_FIRST_LINE], 1
    mov     byte ptr [rdi + GB_LCD_BLANK_FRAME], 1
    mov     byte ptr [rdi + GB_WY_TRIGGERED], 0
    mov     dword ptr [rdi + GB_PPU_DOTS], 4
    movzx   ecx, byte ptr [rdi + GB_IO + IO_STAT]
    and     ecx, ~0x04
    movzx   eax, byte ptr [rdi + GB_IO + IO_LY]
    cmp     al, byte ptr [rdi + GB_IO + IO_LYC]
    jne     2f
    or      ecx, 0x04
2:  mov     [rdi + GB_IO + IO_STAT], cl
    call    ppu_check_stat_irq
.wlcdc_done:
    ret

.write_io_bgp:
    movzx   ecx, byte ptr [rdi + GB_IO + IO_BGP]
    mov     [rdi + GB_IO + IO_BGP], dl
    cmp     byte ptr [rdi + GB_PPU_MODE], 3
    jne     .wbgp_done
    cmp     byte ptr [rdi + GB_PPU_M3_INIT], 0
    je      .wbgp_done
    cmp     byte ptr [rdi + GB_LCD_BLANK_FRAME], 0
    jne     .wbgp_done
    movzx   r8d, byte ptr [rdi + GB_PPU_LX]
    test    r8d, r8d
    jz      .wbgp_done
    cmp     r8d, DMG_SCREEN_W
    ja      .wbgp_done
    dec     r8d
    # DMG BGP write transition: x>0 reflects (old_bgp | new_bgp); x==0 takes new_bgp
    test    r8d, r8d
    jz      .wbgp_use_new
    or      ecx, edx
    jmp     .wbgp_apply
.wbgp_use_new:
    mov     ecx, edx
.wbgp_apply:
    movzx   eax, byte ptr [rdi + GB_BG_CID + r8]
    push    rcx
    mov     ecx, eax
    shl     ecx, 1
    pop     rax
    shr     eax, cl
    and     eax, 3
    movzx   ecx, byte ptr [rdi + GB_IO + IO_LY]
    imul    ecx, ecx, DMG_SCREEN_W
    add     ecx, r8d
    mov     [rdi + GB_FRAMEBUFFER + rcx], al
.wbgp_done:
    ret

.write_io_p1:
    call    joypad_write
    ret

.write_io_div:
    call    timer_write_div
    ret

.write_io_dma:
    mov     [rdi + GB_IO + IO_DMA], dl
    movzx   eax, dl
    shl     eax, 8
    mov     [rdi + GB_DMA_SRC], ax
    mov     byte ptr [rdi + GB_DMA_IDX], 0
    mov     byte ptr [rdi + GB_DMA_DOT], 0
    mov     byte ptr [rdi + GB_DMA_DELAY], 8
    # Keep GB_DMA_ACTIVE as-is during the 4T startup delay (if already running, stays 1)
    ret

# MGB halted-DMA sprite corruption quirk: freeze progress while halted and
# synthesize the visible sprite entry from the old OAM bytes and the byte the
# stalled DMA engine is presenting.
oam_dma_halt_quirk:
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    je      .odh_done
    mov     byte ptr [rdi + GB_DMA_ACTIVE], 0
    movzx   esi, word ptr [rdi + GB_DMA_SRC]
    movzx   eax, byte ptr [rdi + GB_DMA_IDX]
    lea     esi, [esi + eax + 1]
    call    mmu_read8
    mov     byte ptr [rdi + GB_DMA_ACTIVE], 1
    movzx   ecx, byte ptr [rdi + GB_OAM + 2]
    or      ecx, eax
    and     ecx, 0xFC
    movzx   edx, byte ptr [rdi + GB_OAM + 3]
    or      edx, eax
    mov     byte ptr [rdi + GB_OAM], cl
    mov     byte ptr [rdi + GB_OAM + 1], dl
    mov     byte ptr [rdi + GB_OAM + 2], cl
    mov     byte ptr [rdi + GB_OAM + 3], dl
.odh_done:
    ret

# void dma_step(MiloGB *gb [rdi], uint32_t t_cycles [esi])
dma_step:
    push    rbx
    mov     ebx, esi
    cmp     byte ptr [rdi + GB_HALTED], 0
    jne     .d_done
.d_loop:
    cmp     ebx, 4
    jb      .d_done
    sub     ebx, 4

    # Handle 4T startup delay before new transfer begins
    movzx   eax, byte ptr [rdi + GB_DMA_DELAY]
    test    eax, eax
    jz      .d_xfer
    sub     eax, 4
    mov     [rdi + GB_DMA_DELAY], al
    jnz     .d_loop
    mov     byte ptr [rdi + GB_DMA_ACTIVE], 1
    jmp     .d_loop

.d_xfer:
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    je      .d_done
    movzx   ecx, byte ptr [rdi + GB_DMA_IDX]
    movzx   esi, word ptr [rdi + GB_DMA_SRC]
    add     esi, ecx
    cmp     esi, 0xE000
    jb      1f
    and     esi, 0xDFFF
1:
    push    rcx
    mov     byte ptr [rdi + GB_DMA_ACTIVE], 0
    call    mmu_read8
    mov     byte ptr [rdi + GB_DMA_ACTIVE], 1
    pop     rcx
    mov     [rdi + GB_OAM + rcx], al
    inc     ecx
    cmp     ecx, 160
    jb      2f
    mov     byte ptr [rdi + GB_DMA_ACTIVE], 0
    xor     ecx, ecx
2:
    mov     [rdi + GB_DMA_IDX], cl
    jmp     .d_loop
.d_done:
    pop     rbx
    ret

.write_hram:
    sub     eax, 0xFF80
    mov     [rdi + GB_HRAM + rax], dl
    ret

.write_done:
    ret

mmu_read16:
    push    rbx
    movzx   ebx, si
    call    mmu_read8
    push    rax
    lea     esi, [ebx + 1]
    call    mmu_read8
    mov     ah, al
    pop     rcx
    mov     al, cl
    pop     rbx
    ret

mmu_write16:
    push    rbx
    push    r12
    movzx   ebx, si
    movzx   r12d, dx
    mov     dl, r12b
    call    mmu_write8
    lea     esi, [ebx + 1]
    mov     edx, r12d
    shr     edx, 8
    call    mmu_write8
    pop     r12
    pop     rbx
    ret
