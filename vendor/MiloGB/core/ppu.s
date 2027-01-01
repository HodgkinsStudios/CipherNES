.intel_syntax noprefix
.include "core/defs.inc"

.text
.global ppu_reset
.global ppu_step
.global ppu_mode3_end
.global ppu_check_stat_irq
.global ppu_oam_corrupt_write
.global ppu_oam_corrupt_read
.global ppu_oam_corrupt_read_incdec

ppu_reset:
    mov     dword ptr [rdi + GB_PPU_DOTS], 0
    mov     byte ptr [rdi + GB_PPU_MODE], 2
    mov     byte ptr [rdi + GB_PPU_STAT_MODE], 2
    mov     dword ptr [rdi + GB_PPU_MODE_PIPE], 0x02020202
    mov     byte ptr [rdi + GB_FRAME_READY], 0
    mov     byte ptr [rdi + GB_LINE_RENDERED], 0
    mov     byte ptr [rdi + GB_WIN_LINE], 0
    mov     byte ptr [rdi + GB_STAT_LINE], 0
    mov     byte ptr [rdi + GB_LCD_BLANK_FRAME], 0
    mov     byte ptr [rdi + GB_WY_TRIGGERED], 0
    mov     byte ptr [rdi + GB_PPU_M3_INIT], 0
    mov     byte ptr [rdi + GB_PPU_LX], 0
    mov     byte ptr [rdi + GB_PPU_FIFO_CNT], 0
    mov     byte ptr [rdi + GB_PPU_SPR_STALL], 0
    mov     byte ptr [rdi + GB_PPU_WIN_STALL], 0
    mov     word ptr [rdi + GB_PPU_SPR_DONE], 0
    mov     byte ptr [rdi + GB_PPU_SPR_LIST_N], 0
    mov     dword ptr [rdi + GB_PPU_SEEN_TILES], 0
    mov     byte ptr [rdi + GB_IO + IO_LCDC], 0x91
    mov     byte ptr [rdi + GB_IO + IO_STAT], 0x85
    mov     byte ptr [rdi + GB_IO + IO_LY],   0x00
    mov     byte ptr [rdi + GB_IO + IO_BGP],  0xFC
    mov     byte ptr [rdi + GB_IO + IO_OBP0], 0xFF
    mov     byte ptr [rdi + GB_IO + IO_OBP1], 0xFF
    mov     byte ptr [rdi + GB_IO + IO_SCY],  0x00
    mov     byte ptr [rdi + GB_IO + IO_SCX],  0x00
    mov     byte ptr [rdi + GB_IO + IO_WY],   0x00
    mov     byte ptr [rdi + GB_IO + IO_WX],   0x00
    ret

# ------------------------------------------------------------------------------
# void ppu_render_bg_line(MiloGB *gb [rdi], uint32_t ly [esi])
# Complete DMG scanline renderer:
#   - Background + Window (internal window line counter)
#   - OAM Sprites: 40 entries, 10/line cap, 8x8/8x16, X/Y flip, OBP0/OBP1,
#     color-0 transparency, OBJ-to-BG priority bit 7, AND DMG X-priority!
# Stack layout: [rsp+0..159] = bg_color_id[160], [rsp+160..319] = spr_min_x[160]
# ------------------------------------------------------------------------------
ppu_render_bg_line:
    push    rbx
    push    r12
    push    r13
    push    r14
    push    r15
    sub     rsp, 320

    # Initialize spr_min_x[0..159] = 0xFF (no sprite drawn yet)
    xor     ecx, ecx
.init_spr_x:
    mov     byte ptr [rsp + 160 + rcx], 0xFF
    inc     ecx
    cmp     ecx, DMG_SCREEN_W
    jb      .init_spr_x

    mov     r12d, esi
    imul    eax, r12d, DMG_SCREEN_W
    lea     r13, [rdi + GB_FRAMEBUFFER + rax]
    movzx   r14d, byte ptr [rdi + GB_IO + IO_LCDC]

    cmp     byte ptr [rdi + GB_LCD_BLANK_FRAME], 0
    je      .not_blank_frame
    xor     ecx, ecx
.blank_line:
    mov     byte ptr [r13 + rcx], 0
    inc     ecx
    cmp     ecx, DMG_SCREEN_W
    jb      .blank_line
    jmp     .render_done
.not_blank_frame:

    cmp     byte ptr [rdi + GB_PPU_M3_INIT], 0
    je      .legacy_bg_line
    cmp     byte ptr [rdi + GB_PPU_WIN_ACTIVE], 0
    je      .fifo_no_win_inc
    inc     byte ptr [rdi + GB_WIN_LINE]
.fifo_no_win_inc:
    xor     ecx, ecx
.fifo_copy_cid:
    mov     al, [rdi + GB_BG_CID + rcx]
    mov     [rsp + rcx], al
    inc     ecx
    cmp     ecx, DMG_SCREEN_W
    jb      .fifo_copy_cid
    jmp     .do_sprites
.legacy_bg_line:
    test    r14d, 0x01
    jnz     .bg_enabled
    xor     ecx, ecx
.clear_line:
    mov     byte ptr [r13 + rcx], 0
    mov     byte ptr [rsp + rcx], 0
    inc     ecx
    cmp     ecx, DMG_SCREEN_W
    jb      .clear_line
    jmp     .do_sprites

.bg_enabled:
    mov     ebx, 0x1800
    test    r14d, 0x08
    jz      1f
    mov     ebx, 0x1C00
1:
    movzx   r15d, byte ptr [rdi + GB_IO + IO_SCY]
    add     r15d, r12d
    and     r15d, 0xFF
    mov     r8d, r15d
    shr     r8d, 3
    shl     r8d, 5
    and     r15d, 7
    shl     r15d, 1

    movzx   r9d, byte ptr [rdi + GB_IO + IO_SCX]
    movzx   r10d, byte ptr [rdi + GB_IO + IO_BGP]

    xor     ecx, ecx
.px_loop:
    mov     eax, r9d
    add     eax, ecx
    and     eax, 0xFF
    mov     edx, eax
    shr     edx, 3
    and     eax, 7

    add     edx, r8d
    add     edx, ebx
    movzx   r11d, byte ptr [rdi + GB_VRAM + rdx]

    test    r14d, 0x10
    jnz     .unsigned_tile
    movsx   r11d, r11b
    shl     r11d, 4
    add     r11d, 0x1000
    jmp     .fetch_row
.unsigned_tile:
    shl     r11d, 4

.fetch_row:
    add     r11d, r15d
    movzx   esi, byte ptr [rdi + GB_VRAM + r11]
    movzx   edx, byte ptr [rdi + GB_VRAM + r11 + 1]

    push    rcx
    mov     ecx, 7
    sub     ecx, eax
    shr     esi, cl
    and     esi, 1
    shr     edx, cl
    and     edx, 1
    shl     edx, 1
    or      esi, edx
    mov     r11d, esi
    mov     ecx, esi
    shl     ecx, 1
    mov     eax, r10d
    shr     eax, cl
    and     eax, 3
    pop     rcx

    mov     [rsp + rcx], r11b
    mov     [r13 + rcx], al
    inc     ecx
    cmp     ecx, DMG_SCREEN_W
    jb      .px_loop

    # Window Layer (DMG WY == LY latch per frame)
    test    r14d, 0x20
    jz      .do_sprites
    movzx   eax, byte ptr [rdi + GB_IO + IO_WY]
    cmp     r12d, eax
    jne     .wy_chk_latch
    mov     byte ptr [rdi + GB_WY_TRIGGERED], 1
.wy_chk_latch:
    cmp     byte ptr [rdi + GB_WY_TRIGGERED], 0
    je      .do_sprites
    movzx   r9d, byte ptr [rdi + GB_IO + IO_WX]
    sub     r9d, 7
    cmp     r9d, DMG_SCREEN_W
    jge     .do_sprites
    test    r9d, r9d
    jns     1f
    xor     r9d, r9d
1:
    mov     ebx, 0x1800
    test    r14d, 0x40
    jz      2f
    mov     ebx, 0x1C00
2:
    movzx   r15d, byte ptr [rdi + GB_WIN_LINE]
    inc     byte ptr [rdi + GB_WIN_LINE]
    mov     r8d, r15d
    shr     r8d, 3
    shl     r8d, 5
    and     r15d, 7
    shl     r15d, 1

    mov     ecx, r9d
.win_loop:
    mov     eax, ecx
    sub     eax, r9d
    mov     edx, eax
    shr     edx, 3
    and     eax, 7
    add     edx, r8d
    add     edx, ebx
    movzx   r11d, byte ptr [rdi + GB_VRAM + rdx]
    test    r14d, 0x10
    jnz     .win_unsigned
    movsx   r11d, r11b
    shl     r11d, 4
    add     r11d, 0x1000
    jmp     .win_fetch
.win_unsigned:
    shl     r11d, 4
.win_fetch:
    add     r11d, r15d
    movzx   esi, byte ptr [rdi + GB_VRAM + r11]
    movzx   edx, byte ptr [rdi + GB_VRAM + r11 + 1]
    push    rcx
    mov     ecx, 7
    sub     ecx, eax
    shr     esi, cl
    and     esi, 1
    shr     edx, cl
    and     edx, 1
    shl     edx, 1
    or      esi, edx
    mov     r11d, esi
    mov     ecx, esi
    shl     ecx, 1
    mov     eax, r10d
    shr     eax, cl
    and     eax, 3
    pop     rcx
    mov     [rsp + rcx], r11b
    mov     [r13 + rcx], al
    inc     ecx
    cmp     ecx, DMG_SCREEN_W
    jb      .win_loop

    # OAM Sprite Layer (with OBJ-to-BG priority AND DMG X-priority!)
.do_sprites:
    test    r14d, 0x02
    jz      .render_done
    mov     r8d, 8
    test    r14d, 0x04
    jz      1f
    mov     r8d, 16
1:
    xor     ebx, ebx
    xor     r15d, r15d
.oam_loop:
    cmp     ebx, 40
    jge     .render_done
    cmp     r15d, 10
    jge     .render_done

    lea     rax, [rdi + GB_OAM + rbx * 4]
    movzx   esi, byte ptr [rax]
    sub     esi, 16
    mov     edx, r12d
    sub     edx, esi
    js      .next_oam
    cmp     edx, r8d
    jae     .next_oam

    inc     r15d
    movzx   r9d, byte ptr [rax + 1]                # raw OAM X (used for DMG X-priority!)
    mov     r10d, r9d                              # save raw OAM X temporarily
    push    r10                                    # push raw OAM X
    sub     r9d, 8                                 # screen X
    movzx   r10d, byte ptr [rax + 2]               # tile index
    movzx   r11d, byte ptr [rax + 3]               # attributes

    test    r11d, 0x40
    jz      2f
    mov     ecx, r8d
    dec     ecx
    sub     ecx, edx
    mov     edx, ecx
2:
    cmp     r8d, 16
    jne     3f
    and     r10d, 0xFE
3:
    shl     r10d, 4
    shl     edx, 1
    add     r10d, edx
    movzx   esi, byte ptr [rdi + GB_VRAM + r10]
    movzx   edx, byte ptr [rdi + GB_VRAM + r10 + 1]

    push    rbx
    push    r8
    # Stack offset from original rsp is +24 (3 pushed qwords: raw_oam_x, rbx, r8)
    movzx   r8d, byte ptr [rdi + GB_IO + IO_OBP0]
    test    r11d, 0x10
    jz      4f
    movzx   r8d, byte ptr [rdi + GB_IO + IO_OBP1]
4:
    xor     ebx, ebx
.spr_px:
    cmp     ebx, 8
    jge     .spr_done
    lea     eax, [r9d + ebx]
    test    eax, eax
    js      .spr_next_px
    cmp     eax, DMG_SCREEN_W
    jae     .spr_next_px

    # DMG X-priority: skip if existing sprite pixel has <= raw OAM X
    movzx   ecx, byte ptr [rsp + 16]               # raw_oam_x
    cmp     cl, byte ptr [rsp + 24 + 160 + rax]
    jae     .spr_next_px

    # OBJ-to-BG priority (attr bit 7): skip if BG color_id != 0
    test    r11d, 0x80
    jz      .spr_prio_ok
    cmp     byte ptr [rsp + 24 + rax], 0
    jne     .spr_next_px
.spr_prio_ok:

    mov     ecx, 7
    sub     ecx, ebx
    test    r11d, 0x20
    jz      5f
    mov     ecx, ebx
5:
    push    rax
    mov     eax, esi
    shr     eax, cl
    and     eax, 1
    push    rax
    mov     eax, edx
    shr     eax, cl
    and     eax, 1
    shl     eax, 1
    pop     rcx
    or      eax, ecx
    test    eax, eax
    jz      .spr_skip_pop

    mov     ecx, eax
    shl     ecx, 1
    mov     eax, r8d
    shr     eax, cl
    and     eax, 3
    pop     rcx                                    # screen_x
    mov     [r13 + rcx], al
    # Record winning raw OAM X at rsp+24+160+screen_x
    movzx   eax, byte ptr [rsp + 16]
    mov     [rsp + 24 + 160 + rcx], al
    jmp     .spr_next_px
.spr_skip_pop:
    pop     rcx
.spr_next_px:
    inc     ebx
    jmp     .spr_px
.spr_done:
    pop     r8
    pop     rbx
    add     rsp, 8                                 # pop raw_oam_x

.next_oam:
    inc     ebx
    jmp     .oam_loop

.render_done:
    add     rsp, 320
    pop     r15
    pop     r14
    pop     r13
    pop     r12
    pop     rbx
    ret

ppu_step:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jnz     .lcd_on
    mov     byte ptr [rdi + GB_IO + IO_LY], 0
    mov     dword ptr [rdi + GB_PPU_DOTS], 0
    mov     byte ptr [rdi + GB_PPU_MODE], 0
    mov     byte ptr [rdi + GB_PPU_STAT_MODE], 0
    mov     dword ptr [rdi + GB_PPU_MODE_PIPE], 0
    mov     byte ptr [rdi + GB_LINE_RENDERED], 0
    mov     byte ptr [rdi + GB_WIN_LINE], 0
    mov     byte ptr [rdi + GB_LCD_BLANK_FRAME], 0
    mov     byte ptr [rdi + GB_WY_TRIGGERED], 0
    mov     byte ptr [rdi + GB_PPU_M3_INIT], 0
    mov     byte ptr [rdi + GB_PPU_LX], 0
    mov     byte ptr [rdi + GB_PPU_FIFO_CNT], 0
    mov     byte ptr [rdi + GB_PPU_SPR_STALL], 0
    mov     byte ptr [rdi + GB_PPU_WIN_STALL], 0
    mov     word ptr [rdi + GB_PPU_SPR_DONE], 0
    mov     byte ptr [rdi + GB_PPU_SPR_LIST_N], 0
    mov     dword ptr [rdi + GB_PPU_SEEN_TILES], 0
    and     byte ptr [rdi + GB_IO + IO_STAT], 0xFC
    ret

.lcd_on:
    push    rbx
    mov     ebx, esi
.dot_loop:
    test    ebx, ebx
    jz      .dot_done
    dec     ebx

    mov     eax, [rdi + GB_PPU_DOTS]
    inc     eax

    cmp     eax, DMG_CYCLES_PER_LINE
    jb      .update_mode

    sub     eax, DMG_CYCLES_PER_LINE
    mov     byte ptr [rdi + GB_LINE_RENDERED], 0
    mov     byte ptr [rdi + GB_LCD_FIRST_LINE], 0
    mov     byte ptr [rdi + GB_PPU_M3_INIT], 0
    mov     byte ptr [rdi + GB_PPU_LX], 0
    mov     byte ptr [rdi + GB_PPU_FIFO_CNT], 0
    mov     byte ptr [rdi + GB_PPU_SPR_STALL], 0
    mov     byte ptr [rdi + GB_PPU_WIN_STALL], 0
    mov     word ptr [rdi + GB_PPU_SPR_DONE], 0
    mov     byte ptr [rdi + GB_PPU_SPR_LIST_N], 0
    mov     dword ptr [rdi + GB_PPU_SEEN_TILES], 0
    movzx   ecx, byte ptr [rdi + GB_IO + IO_LY]
    inc     ecx

    cmp     ecx, DMG_VBLANK_LINE
    jne     .check_frame_end
    mov     byte ptr [rdi + GB_FRAME_READY], 1
    mov     byte ptr [rdi + GB_WIN_LINE], 0
    mov     byte ptr [rdi + GB_LCD_BLANK_FRAME], 0
    mov     byte ptr [rdi + GB_WY_TRIGGERED], 0
    jmp     .store_ly

.check_frame_end:
    cmp     ecx, DMG_LINES_PER_FRAME
    jb      .store_ly
    xor     ecx, ecx
    mov     byte ptr [rdi + GB_WIN_LINE], 0

.store_ly:
    mov     [rdi + GB_IO + IO_LY], cl
    movzx   edx, byte ptr [rdi + GB_IO + IO_STAT]
    and     edx, ~0x04
    cmp     cl, byte ptr [rdi + GB_IO + IO_LYC]
    jne     .no_lyc
    or      edx, 0x04
.no_lyc:
    mov     [rdi + GB_IO + IO_STAT], dl

.update_mode:
    mov     [rdi + GB_PPU_DOTS], eax
    movzx   ecx, byte ptr [rdi + GB_IO + IO_LY]
    cmp     ecx, DMG_VBLANK_LINE
    jae     .mode_vblank
.vm_visible:
    # Line 0 mode 2 STAT interrupt: occurs a few dots after line start on subsequent frames
    cmp     eax, 2
    jne     .vm_chk_m2prev
    test    ecx, ecx
    jnz     .vm_chk_m2prev
    cmp     byte ptr [rdi + GB_LCD_FIRST_LINE], 0
    jne     .vm_chk_m2prev
    push    rax
    push    rcx
    call    ppu_mode2_irq
    pop     rcx
    pop     rax
.vm_chk_m2prev:
    # Mode 2 STAT interrupt event: 4 dots before the next visible line (LY 1..143)
    cmp     eax, 452
    jne     .vm_chk_line
    cmp     ecx, 143
    jae     .vm_chk_line
.vm_fire_m2:
    push    rax
    push    rcx
    call    ppu_mode2_irq
    pop     rcx
    pop     rax

.vm_chk_line:
    # Compute Mode 3 end threshold: S=253+(SCX&7), first line S0=255+(SCX&7)
    movzx   edx, byte ptr [rdi + GB_IO + IO_SCX]
    and     edx, 7
    add     edx, 253
    cmp     byte ptr [rdi + GB_LCD_FIRST_LINE], 0
    je      .vm_not_first
    add     edx, 2
    lea     esi, [rdx - 1]
    cmp     eax, esi
    jne     1f
    push    rax
    push    rcx
    push    rdx
    call    ppu_mode0_irq
    pop     rdx
    pop     rcx
    pop     rax
1:
    cmp     eax, 84
    jae     .vm_first_m3
    # First line early mode 0; FIFO starts at dot 83
    cmp     eax, 83
    jb      .vm_first_m0_mode
    push    rax
    push    rcx
    mov     edx, ecx
    mov     esi, 1
    call    ppu_m3_tick_dots
    pop     rcx
    pop     rax
.vm_first_m0_mode:
    xor     edx, edx
    jmp     .set_mode
.vm_first_m3:
    cmp     eax, edx
    jb      .vm_first_m3_tick
    cmp     byte ptr [rdi + GB_PPU_LX], DMG_SCREEN_W
    jae     .vm_finish_line
.vm_first_m3_tick:
    push    rax
    push    rcx
    mov     edx, ecx
    mov     esi, 1
    call    ppu_m3_tick_dots
    pop     rcx
    pop     rax
    mov     dl, 3
    jmp     .set_mode

.vm_not_first:
    lea     esi, [rdx - 1]
    movzx   r8d, byte ptr [rdi + GB_IO + IO_SCX]
    and     r8d, 7
    cmp     r8d, 2
    je      2f
    cmp     r8d, 6
    jne     3f
2:  dec     esi
3:  cmp     eax, esi
    jne     1f
    push    rax
    push    rcx
    push    rdx
    call    ppu_mode0_irq
    pop     rdx
    pop     rcx
    pop     rax
1:
    cmp     eax, 83
    jae     .vm_normal_m3
    # Dots < 83: Mode 2 (pixel FIFO starts at dot 83)
    jmp     .mode_oam
.vm_normal_m3:
    cmp     eax, edx
    jb      .vm_normal_tick
    cmp     byte ptr [rdi + GB_PPU_LX], 158
    jb      .vm_normal_tick
.vm_normal_drain:
    cmp     byte ptr [rdi + GB_PPU_LX], DMG_SCREEN_W
    jae     .vm_finish_line
    push    rax
    push    rcx
    movzx   edx, byte ptr [rdi + GB_PPU_LX]
    push    rdx
    mov     edx, ecx
    mov     esi, 1
    call    ppu_m3_tick_dots
    pop     rdx
    pop     rcx
    pop     rax
    cmp     dl, byte ptr [rdi + GB_PPU_LX]
    jne     .vm_normal_drain
    # A stall/fetch dot occurred: consume this dot in mode 3 and resume next dot
    mov     dl, 3
    jmp     .set_mode
.vm_normal_tick:
    push    rax
    push    rcx
    mov     edx, ecx
    mov     esi, 1
    call    ppu_m3_tick_dots
    pop     rcx
    pop     rax
    mov     dl, 3
    jmp     .set_mode

.vm_finish_line:
    cmp     byte ptr [rdi + GB_LINE_RENDERED], 0
    jne     .mode_hblank
    mov     byte ptr [rdi + GB_LINE_RENDERED], 1
    push    rax
    push    rcx
    mov     esi, ecx
    call    ppu_render_bg_line
    pop     rcx
    pop     rax
.mode_hblank:
    mov     dl, 0
    jmp     .set_mode
.mode_vblank:
    cmp     eax, 5
    jne     1f
    cmp     ecx, DMG_VBLANK_LINE
    jne     1f
    cmp     byte ptr [rdi + GB_HALTED], 0
    je      2f
    mov     byte ptr [rdi + GB_HALT_NOEXTRA], 1
2:  or      byte ptr [rdi + GB_IO + IO_IF], INT_VBLANK
1:  mov     dl, 1
    jmp     .set_mode
.mode_oam:
    mov     dl, 2
    jmp     .set_mode
.set_mode:
    mov     [rdi + GB_PPU_MODE], dl
    # Shift 4-dot STAT mode visibility pipeline
    mov     eax, [rdi + GB_PPU_MODE_PIPE]
    shr     eax, 8
    movzx   ecx, dl
    shl     ecx, 24
    or      eax, ecx
    mov     [rdi + GB_PPU_MODE_PIPE], eax
    mov     [rdi + GB_PPU_STAT_MODE], dl
    movzx   ecx, byte ptr [rdi + GB_IO + IO_STAT]
    and     ecx, 0xFC
    or      cl, dl
    mov     [rdi + GB_IO + IO_STAT], cl
    call    ppu_check_stat_irq
    jmp     .dot_loop
.dot_done:
    pop     rbx
    ret

# DMG combined STAT IRQ line rising-edge detector (stat_irq_blocking accuracy)
# Clobbers: eax, ecx, edx
ppu_check_stat_irq:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .stat_line_low
    movzx   ecx, byte ptr [rdi + GB_IO + IO_STAT]
    mov     edx, ecx
    and     edx, 0x03                # mode 0..3
    xor     eax, eax                 # new stat_line = 0
    # LYC == LY (STAT bit 6 && bit 2)
    test    ecx, 0x40
    jz      1f
    test    ecx, 0x04
    jz      1f
    mov     eax, 1
1:
    # Mode 0 HBlank (bit 3) — DMG Mode 0 STAT IRQ fires 4T (1 M-cycle) after Mode 0 entry
    test    ecx, 0x08
    jz      2f
    test    edx, edx
    jnz     2f
    mov     eax, 1
2:
    # Mode 1 VBlank (bit 4; DMG also checks bit 5 Mode 2 on LY=144 entry)
    cmp     edx, 1
    jne     3f
    test    ecx, 0x10
    jnz     21f
    cmp     byte ptr [rdi + GB_IO + IO_LY], 144
    jne     3f
    test    ecx, 0x20
    jz      3f
    cmp     dword ptr [rdi + GB_PPU_DOTS], 5
    jb      3f
    cmp     byte ptr [rdi + GB_HALTED], 0
    je      22f
    mov     byte ptr [rdi + GB_HALT_NOEXTRA], 1
22: mov     eax, 1
    jmp     3f
21: mov     eax, 1
3:
4:
    movzx   edx, byte ptr [rdi + GB_STAT_LINE]
    mov     [rdi + GB_STAT_LINE], al
    test    edx, edx
    jnz     .stat_irq_done
    test    eax, eax
    jz      .stat_irq_done
    or      byte ptr [rdi + GB_IO + IO_IF], INT_LCDSTAT
.stat_irq_done:
    ret
.stat_line_low:
    ret

# Mode 0 STAT interrupt event: evaluated 2 dots before visible Mode 0 STAT bits.
# Clobbers eax, ecx, edx
ppu_mode0_irq:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .m0i_done
    movzx   ecx, byte ptr [rdi + GB_IO + IO_STAT]
    xor     eax, eax
    test    ecx, 0x40
    jz      1f
    test    ecx, 0x04
    jz      1f
    mov     eax, 1
1:
    test    ecx, 0x08
    jz      2f
    mov     eax, 1
2:
    movzx   edx, byte ptr [rdi + GB_STAT_LINE]
    mov     [rdi + GB_STAT_LINE], al
    test    edx, edx
    jnz     .m0i_done
    test    eax, eax
    jz      .m0i_done
    or      byte ptr [rdi + GB_IO + IO_IF], INT_LCDSTAT
.m0i_done:
    ret

# Mode 2 STAT interrupt event (OAM search): evaluated 4 dots before visible line start.
# Clobbers eax, ecx, edx
ppu_mode2_irq:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .m2i_done
    movzx   ecx, byte ptr [rdi + GB_IO + IO_STAT]
    xor     eax, eax
    test    ecx, 0x40
    jz      1f
    test    ecx, 0x04
    jz      1f
    mov     eax, 1
1:
    test    ecx, 0x20
    jz      2f
    mov     eax, 1
2:
    # Keep an active Mode 0 STAT line high across the Mode 2 edge check
    test    ecx, 0x08
    jz      3f
    cmp     byte ptr [rdi + GB_PPU_MODE], 0
    jne     3f
    mov     eax, 1
3:
    movzx   edx, byte ptr [rdi + GB_STAT_LINE]
    mov     [rdi + GB_STAT_LINE], al
    test    edx, edx
    jnz     .m2i_done
    test    eax, eax
    jz      .m2i_done
    or      byte ptr [rdi + GB_IO + IO_IF], INT_LCDSTAT
.m2i_done:
    ret

# Helper: compute Mode 3 end dot for scanline esi (80 + 172 + SCX%8 + sprite penalties)
# Returns eax = end dot, clobbers eax, ecx, edx, r8d, r9d, r10d, r11d
ppu_mode3_end:
    sub     rsp, 8
    mov     dword ptr [rsp], 0      # seen_tiles bitmask (cols 0..31)
    movzx   eax, byte ptr [rdi + GB_IO + IO_SCX]
    and     eax, 7
    mov     r11d, eax               # r11d = SCX & 7
    add     eax, 256
    cmp     byte ptr [rdi + GB_LCD_FIRST_LINE], 0
    je      .m3e_not_first
    add     eax, 0
.m3e_not_first:
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x02
    jz      .m3e_done
    mov     r8d, 8
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x04
    jz      1f
    mov     r8d, 16
1:  xor     ecx, ecx                # OAM index 0..39
    xor     r9d, r9d                # visible sprite count (cap 10)
.m3e_loop:
    cmp     ecx, 40
    jae     .m3e_done
    cmp     r9d, 10
    jae     .m3e_done
    movzx   edx, byte ptr [rdi + GB_OAM + rcx * 4]
    sub     edx, 16
    mov     r10d, esi
    sub     r10d, edx
    js      .m3e_next
    cmp     r10d, r8d
    jae     .m3e_next
    movzx   edx, byte ptr [rdi + GB_OAM + rcx * 4 + 1]   # OAM X
    cmp     edx, 168
    jae     .m3e_next
    inc     r9d
    add     eax, 6                  # base sprite fetch penalty
    # Tile alignment penalty: max(0, 5 - ((X + SCX) & 7)), once per BG tile column
    add     edx, r11d
    mov     r10d, edx
    shr     r10d, 3
    and     r10d, 31
    bts     dword ptr [rsp], r10d
    jc      .m3e_next
    and     edx, 7
    cmp     edx, 5
    jae     .m3e_next
    add     eax, 5
    sub     eax, edx
.m3e_next:
    inc     ecx
    jmp     .m3e_loop
.m3e_done:
    add     rsp, 8
    # DMG window trigger Mode 3 penalty (+6 dots when window enabled, WY triggered, WX <= 166)
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x20
    jz      .m3e_ret
    cmp     byte ptr [rdi + GB_IO + IO_WX], 165
    jae     .m3e_ret
    cmp     byte ptr [rdi + GB_WY_TRIGGERED], 0
    jne     .m3e_win_pen
    movzx   edx, byte ptr [rdi + GB_IO + IO_WY]
    cmp     esi, edx
    jne     .m3e_ret
.m3e_win_pen:
    add     eax, 6
.m3e_ret:
    ret

# ------------------------------------------------------------------------------
# DMG OAM Corruption Bug helpers (Mode 2 scanline row = GB_PPU_DOTS >> 2)
# Clobbers: eax, ecx, edx, r8, r9, r10, r11 (preserves rbx, r12, r13, rdi)
# ------------------------------------------------------------------------------
ppu_oam_corrupt_write:
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    jne     .oamc_done
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .oamc_done
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jne     .oamc_done
    mov     ecx, [rdi + GB_PPU_DOTS]
    add     ecx, 3
    shr     ecx, 2
    test    ecx, ecx
    jz      .oamc_done
    cmp     ecx, 20
    jae     .oamc_done
    shl     ecx, 3                  # curr = row * 8
    lea     edx, [ecx - 8]          # prev = (row - 1) * 8
    movzx   r8d, word ptr [rdi + GB_OAM + rcx]       # a
    movzx   r9d, word ptr [rdi + GB_OAM + rdx]       # b
    movzx   r10d, word ptr [rdi + GB_OAM + rdx + 4]  # c
    # ((a ^ c) & (b ^ c)) ^ c
    xor     r8d, r10d
    xor     r9d, r10d
    and     r8d, r9d
    xor     r8d, r10d
    mov     word ptr [rdi + GB_OAM + rcx], r8w
    # Copy prev+2..prev+7 -> curr+2..curr+7 (6 bytes)
    movzx   eax, word ptr [rdi + GB_OAM + rdx + 2]
    mov     word ptr [rdi + GB_OAM + rcx + 2], ax
    mov     eax, dword ptr [rdi + GB_OAM + rdx + 4]
    mov     dword ptr [rdi + GB_OAM + rcx + 4], eax
.oamc_done:
    ret

# Direct OAM write during the first dots of a scanline, when the PPU has not
# yet blocked OAM and accessed_oam_row == 0 (DMG row-0 write shuffle).
# Inputs: rdi = gb, eax = 0xFE00..0xFEFF address, dl = value.
# Clobbers: eax, ecx, r8d, r9d, r10d.
.globl ppu_oam_write_unblocked_row0
ppu_oam_write_unblocked_row0:
    sub     eax, 0xFE00
    movzx   ecx, al
    mov     [rdi + GB_OAM + rcx], dl
    mov     r8d, ecx
    and     r8d, 0xF8                # base = addr & 0xF8
    mov     r9d, ecx
    and     r9d, 0xFE                # addr & 0xFE
    # oam[0] = glitch(oam[0], oam[base], oam[addr & 0xFE])
    movzx   eax, byte ptr [rdi + GB_OAM]
    movzx   r10d, byte ptr [rdi + GB_OAM + r8]
    movzx   ecx, byte ptr [rdi + GB_OAM + r9]
    xor     eax, ecx
    xor     r10d, ecx
    and     eax, r10d
    xor     eax, ecx
    mov     [rdi + GB_OAM], al
    # oam[1] = glitch(oam[1], oam[base+1], oam[(addr & 0xFE)|1])
    movzx   eax, byte ptr [rdi + GB_OAM + 1]
    movzx   r10d, byte ptr [rdi + GB_OAM + r8 + 1]
    or      r9d, 1
    movzx   ecx, byte ptr [rdi + GB_OAM + r9]
    xor     eax, ecx
    xor     r10d, ecx
    and     eax, r10d
    xor     eax, ecx
    mov     [rdi + GB_OAM + 1], al
    # Copy oam[base+2..base+7] -> oam[2..7]
    movzx   eax, word ptr [rdi + GB_OAM + r8 + 2]
    mov     word ptr [rdi + GB_OAM + 2], ax
    mov     eax, dword ptr [rdi + GB_OAM + r8 + 4]
    mov     dword ptr [rdi + GB_OAM + 4], eax
    ret

ppu_oam_corrupt_read:
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    jne     .oamr_done
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .oamr_done
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jne     .oamr_done
    mov     ecx, [rdi + GB_PPU_DOTS]
    add     ecx, 3
    shr     ecx, 2
    test    ecx, ecx
    jz      .oamr_done
    cmp     ecx, 20
    jae     .oamr_done
    shl     ecx, 3
    lea     edx, [ecx - 8]
    movzx   r8d, word ptr [rdi + GB_OAM + rcx]       # a
    movzx   r9d, word ptr [rdi + GB_OAM + rdx]       # b
    movzx   r10d, word ptr [rdi + GB_OAM + rdx + 4]  # c
    # b | (a & c)
    and     r8d, r10d
    or      r8d, r9d
    mov     word ptr [rdi + GB_OAM + rcx], r8w
    movzx   eax, word ptr [rdi + GB_OAM + rdx + 2]
    mov     word ptr [rdi + GB_OAM + rcx + 2], ax
    mov     eax, dword ptr [rdi + GB_OAM + rdx + 4]
    mov     dword ptr [rdi + GB_OAM + rcx + 4], eax
.oamr_done:
    ret

ppu_oam_corrupt_read_incdec:
    cmp     byte ptr [rdi + GB_DMA_ACTIVE], 0
    jne     .oamri_done
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x80
    jz      .oamri_done
    cmp     byte ptr [rdi + GB_PPU_MODE], 2
    jne     .oamri_done
    mov     ecx, [rdi + GB_PPU_DOTS]
    add     ecx, 3
    shr     ecx, 2
    cmp     ecx, 4
    jb      .oamri_rd
    cmp     ecx, 19
    jae     .oamri_rd
    shl     ecx, 3                  # curr = row * 8
    lea     edx, [ecx - 8]          # prev1
    lea     eax, [ecx - 16]         # prev2
    movzx   r8d, word ptr [rdi + GB_OAM + rax]       # a = prev2[0]
    movzx   r9d, word ptr [rdi + GB_OAM + rdx]       # b = prev1[0]
    movzx   r10d, word ptr [rdi + GB_OAM + rcx]      # c = curr[0]
    movzx   r11d, word ptr [rdi + GB_OAM + rdx + 4]  # d = prev1[4]
    # (b & (a | c | d)) | (a & c & d)
    push    rax
    mov     eax, r8d
    or      eax, r10d
    or      eax, r11d
    and     eax, r9d
    and     r8d, r10d
    and     r8d, r11d
    or      eax, r8d
    mov     word ptr [rdi + GB_OAM + rdx], ax
    pop     rax
    # Copy prev1 (8 bytes) -> prev2 and curr
    mov     r8, qword ptr [rdi + GB_OAM + rdx]
    mov     qword ptr [rdi + GB_OAM + rax], r8
    mov     qword ptr [rdi + GB_OAM + rcx], r8
.oamri_rd:
.oamri_done:
    ret

# ------------------------------------------------------------------------------
# void ppu_m3_tick_dots(MiloGB *gb [rdi], uint32_t dots [esi], uint32_t ly [edx])
# 1-T-cycle dot-level DMG Mode 3 BG/Window Pixel FIFO (live BGP, LCDC, SCX, WY/WX)
# Clobbers: eax, ecx, edx, r8d, r9d, r10d, r11d (preserves rdi, rbx, r12..r15)
# ------------------------------------------------------------------------------
ppu_m3_tick_dots:
    push    rbx
    push    r12
    push    r13
    push    r14
    mov     r12d, esi              # remaining dots
    mov     r13d, edx              # ly

    cmp     byte ptr [rdi + GB_PPU_M3_INIT], 0
    jne     .fifo_loop
    mov     byte ptr [rdi + GB_PPU_M3_INIT], 1
    mov     byte ptr [rdi + GB_PPU_LX], 0
    mov     byte ptr [rdi + GB_PPU_FETCH_X], 0
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 0
    mov     byte ptr [rdi + GB_PPU_FIFO_CNT], 0
    mov     byte ptr [rdi + GB_PPU_WIN_ACTIVE], 0
    mov     byte ptr [rdi + GB_PPU_FIRST_FETCH], 1
    mov     byte ptr [rdi + GB_PPU_SPR_STALL], 0
    mov     byte ptr [rdi + GB_PPU_WIN_STALL], 0
    mov     word ptr [rdi + GB_PPU_SPR_DONE], 0
    mov     dword ptr [rdi + GB_PPU_SEEN_TILES], 0
    movzx   eax, byte ptr [rdi + GB_IO + IO_SCX]
    and     eax, 7
    mov     [rdi + GB_PPU_SCX_DROP], al
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x20
    jz      .m3_scan_oam
    movzx   eax, byte ptr [rdi + GB_IO + IO_WY]
    cmp     r13d, eax
    jne     .m3_scan_oam
    mov     byte ptr [rdi + GB_WY_TRIGGERED], 1

.m3_scan_oam:
    # Scan OAM 0..39 for up to 10 visible sprites on scanline ly (r13d)
    mov     r8d, 8
    test    byte ptr [rdi + GB_IO + IO_LCDC], 0x04
    jz      1f
    mov     r8d, 16
1:  xor     ecx, ecx               # OAM index
    xor     r9d, r9d               # count (max 10)
.m3_oam_loop:
    cmp     ecx, 40
    jae     .m3_oam_done
    cmp     r9d, 10
    jae     .m3_oam_done
    movzx   edx, byte ptr [rdi + GB_OAM + rcx * 4]
    sub     edx, 16
    mov     r10d, r13d
    sub     r10d, edx
    js      .m3_oam_next
    cmp     r10d, r8d
    jae     .m3_oam_next
    movzx   edx, byte ptr [rdi + GB_OAM + rcx * 4 + 1]   # OAM X
    cmp     edx, 168
    jae     .m3_oam_next
    mov     [rdi + GB_PPU_SPR_LIST_X + r9], dl
    inc     r9d
.m3_oam_next:
    inc     ecx
    jmp     .m3_oam_loop
.m3_oam_done:
    mov     [rdi + GB_PPU_SPR_LIST_N], r9b

.fifo_loop:
    test    r12d, r12d
    jz      .fifo_done
    dec     r12d

    movzx   r14d, byte ptr [rdi + GB_IO + IO_LCDC]
    movzx   ebx, byte ptr [rdi + GB_PPU_LX]
    cmp     ebx, DMG_SCREEN_W
    jae     .fifo_done

    # Active sprite fetch stall?
    cmp     byte ptr [rdi + GB_PPU_SPR_STALL], 0
    je      .chk_win_stall
    dec     byte ptr [rdi + GB_PPU_SPR_STALL]
    jmp     .fifo_loop

.chk_win_stall:
    # Active window reset stall?
    cmp     byte ptr [rdi + GB_PPU_WIN_STALL], 0
    je      .chk_spr_trig
    dec     byte ptr [rdi + GB_PPU_WIN_STALL]
    jmp     .fifo_loop

.chk_spr_trig:
    # Trigger dot-level sprite fetch stall when OAM X <= LX + 8
    cmp     byte ptr [rdi + GB_PPU_FIRST_FETCH], 0
    jne     .chk_win_trig
    test    r14d, 0x02
    jz      .chk_win_trig
    movzx   r9d, byte ptr [rdi + GB_PPU_SPR_LIST_N]
    test    r9d, r9d
    jz      .chk_win_trig
    lea     r10d, [ebx + 8]        # LX + 8
    xor     ecx, ecx
    movzx   r11d, word ptr [rdi + GB_PPU_SPR_DONE]
.spr_trig_loop:
    cmp     ecx, r9d
    jae     .chk_win_trig
    bt      r11d, ecx
    jc      .spr_trig_next
    movzx   edx, byte ptr [rdi + GB_PPU_SPR_LIST_X + rcx]
    cmp     edx, r10d
    ja      .spr_trig_next
    # Found unfetched sprite at OAM X <= LX + 8!
    bts     r11d, ecx
    mov     [rdi + GB_PPU_SPR_DONE], r11w
    mov     eax, 6                 # base sprite fetch stall
    test    edx, edx               # X == 0: alignment penalty is always 5
    jnz     .spr_nz_x
    bts     dword ptr [rdi + GB_PPU_SEEN_TILES], 0
    jc      .spr_stall_set
    add     eax, 5
    jmp     .spr_stall_set
.spr_nz_x:
    movzx   r8d, byte ptr [rdi + GB_IO + IO_SCX]
    add     edx, r8d               # X + SCX (full)
    mov     r8d, edx
    shr     r8d, 3
    and     r8d, 31
    bts     dword ptr [rdi + GB_PPU_SEEN_TILES], r8d
    jc      .spr_stall_set
    and     edx, 7
    cmp     edx, 5
    jae     .spr_stall_set
    mov     r8d, 5
    sub     r8d, edx
    add     eax, r8d
.spr_stall_set:
    dec     eax                    # current dot counts as stall dot 1
    mov     [rdi + GB_PPU_SPR_STALL], al
    jmp     .fifo_loop
.spr_trig_next:
    inc     ecx
    jmp     .spr_trig_loop

.chk_win_trig:
    # Check window activation at current screen X (after initial dummy fetch)
    cmp     byte ptr [rdi + GB_PPU_FIRST_FETCH], 0
    jne     .fifo_shift
    cmp     byte ptr [rdi + GB_PPU_SCX_DROP], 0
    jne     .fifo_shift
    cmp     byte ptr [rdi + GB_PPU_WIN_ACTIVE], 0
    jne     .fifo_shift
    test    r14d, 0x20
    jz      .fifo_shift
    cmp     byte ptr [rdi + GB_WY_TRIGGERED], 0
    je      .fifo_shift
    movzx   eax, byte ptr [rdi + GB_IO + IO_WX]
    cmp     eax, 166
    jae     .fifo_shift
    lea     ecx, [ebx + 7]
    cmp     ecx, eax
    jb      .fifo_shift
    mov     byte ptr [rdi + GB_PPU_WIN_ACTIVE], 1
    mov     byte ptr [rdi + GB_PPU_FETCH_X], 0
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 1
    movzx   edx, byte ptr [rdi + GB_PPU_FIFO_CNT]
    mov     byte ptr [rdi + GB_PPU_FIFO_CNT], 0
    mov     byte ptr [rdi + GB_PPU_SCX_DROP], 0
    xor     ecx, ecx
    test    eax, eax
    jnz     1f
    mov     ecx, 1                  # WX=0: +1 dot extra window penalty
1:  test    edx, edx
    jnz     2f
    add     ecx, 7                  # no buffered pixel to replace: full fetch latency
2:  mov     [rdi + GB_PPU_WIN_STALL], cl
    # Fetch window tile id for FETCH_X=0 now (saves one dot vs normal fetcher)
    mov     r8d, 0x1800
    test    r14d, 0x40
    jz      2f
    mov     r8d, 0x1C00
2:  movzx   r9d, byte ptr [rdi + GB_WIN_LINE]
    shr     r9d, 3
    shl     r9d, 5
    add     r8d, r9d
    movzx   eax, byte ptr [rdi + GB_VRAM + r8]
    mov     [rdi + GB_PPU_TILE_ID], al
    jmp     .fifo_fetch

.fifo_shift:
    cmp     byte ptr [rdi + GB_PPU_FIFO_CNT], 0
    je      .fifo_fetch
    dec     byte ptr [rdi + GB_PPU_FIFO_CNT]
    movzx   eax, byte ptr [rdi + GB_PPU_FIFO_LO]
    movzx   ecx, byte ptr [rdi + GB_PPU_FIFO_HI]
    mov     r8d, eax
    shr     r8d, 7
    mov     r9d, ecx
    shr     r9d, 7
    shl     r9d, 1
    or      r8d, r9d               # raw color_id 0..3
    shl     eax, 1
    shl     ecx, 1
    mov     [rdi + GB_PPU_FIFO_LO], al
    mov     [rdi + GB_PPU_FIFO_HI], cl

    cmp     byte ptr [rdi + GB_PPU_SCX_DROP], 0
    je      .fifo_emit
    dec     byte ptr [rdi + GB_PPU_SCX_DROP]
    jmp     .fifo_fetch

.fifo_emit:
    test    r14d, 0x01
    jnz     1f
    xor     r8d, r8d
1:  mov     [rdi + GB_BG_CID + rbx], r8b
    cmp     byte ptr [rdi + GB_LCD_BLANK_FRAME], 0
    je      2f
    xor     eax, eax
    jmp     3f
2:  movzx   eax, byte ptr [rdi + GB_IO + IO_BGP]
    mov     ecx, r8d
    shl     ecx, 1
    shr     eax, cl
    and     eax, 3
3:  imul    ecx, r13d, DMG_SCREEN_W
    add     ecx, ebx
    mov     [rdi + GB_FRAMEBUFFER + rcx], al
    inc     ebx
    mov     [rdi + GB_PPU_LX], bl

.fifo_fetch:
    movzx   eax, byte ptr [rdi + GB_PPU_FETCH_ST]
    cmp     eax, 0
    je      .ff_tile
    cmp     eax, 2
    je      .ff_lo
    cmp     eax, 4
    je      .ff_hi_or_first
    cmp     eax, 6
    jae     .ff_push
    inc     eax
    mov     [rdi + GB_PPU_FETCH_ST], al
    jmp     .fifo_loop

.ff_tile:
    cmp     byte ptr [rdi + GB_PPU_WIN_ACTIVE], 0
    jne     .fft_win
    mov     r8d, 0x1800
    test    r14d, 0x08
    jz      1f
    mov     r8d, 0x1C00
1:  movzx   r9d, byte ptr [rdi + GB_IO + IO_SCY]
    add     r9d, r13d
    and     r9d, 0xFF
    shr     r9d, 3
    shl     r9d, 5
    movzx   r10d, byte ptr [rdi + GB_IO + IO_SCX]
    cmp     byte ptr [rdi + GB_PPU_FETCH_X], 0
    je      4f
    movzx   r11d, byte ptr [rdi + GB_PPU_LX]
    add     r10d, r11d
    add     r10d, 8
4:  shr     r10d, 3
    and     r10d, 0x1F
    add     r8d, r9d
    add     r8d, r10d
    movzx   eax, byte ptr [rdi + GB_VRAM + r8]
    mov     [rdi + GB_PPU_TILE_ID], al
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 1
    jmp     .fifo_loop
.fft_win:
    mov     r8d, 0x1800
    test    r14d, 0x40
    jz      1f
    mov     r8d, 0x1C00
1:  movzx   r9d, byte ptr [rdi + GB_WIN_LINE]
    shr     r9d, 3
    shl     r9d, 5
    movzx   r10d, byte ptr [rdi + GB_PPU_FETCH_X]
    and     r10d, 0x1F
    add     r8d, r9d
    add     r8d, r10d
    movzx   eax, byte ptr [rdi + GB_VRAM + r8]
    mov     [rdi + GB_PPU_TILE_ID], al
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 1
    jmp     .fifo_loop

.ff_lo:
    call    .ff_calc_addr
    movzx   eax, byte ptr [rdi + GB_VRAM + r11]
    mov     [rdi + GB_PPU_TILE_LO], al
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 3
    jmp     .fifo_loop

.ff_hi_or_first:
    cmp     byte ptr [rdi + GB_PPU_FIRST_FETCH], 0
    je      .ff_hi
    mov     byte ptr [rdi + GB_PPU_FIRST_FETCH], 0
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 0
    jmp     .fifo_loop

.ff_hi:
    call    .ff_calc_addr
    movzx   eax, byte ptr [rdi + GB_VRAM + r11 + 1]
    mov     [rdi + GB_PPU_TILE_HI], al
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 5
    jmp     .fifo_loop

.ff_push:
    cmp     byte ptr [rdi + GB_PPU_FIFO_CNT], 0
    jne     .fifo_loop
    cmp     byte ptr [rdi + GB_PPU_FIRST_FETCH], 0
    je      .ff_do_push
    cmp     eax, 6
    jae     .ff_first_done
    inc     eax
    mov     [rdi + GB_PPU_FETCH_ST], al
    jmp     .fifo_loop
.ff_first_done:
    mov     byte ptr [rdi + GB_PPU_FIRST_FETCH], 0
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 0
    jmp     .fifo_loop
.ff_do_push:
    mov     al, [rdi + GB_PPU_TILE_LO]
    mov     cl, [rdi + GB_PPU_TILE_HI]
    mov     [rdi + GB_PPU_FIFO_LO], al
    mov     [rdi + GB_PPU_FIFO_HI], cl
    mov     byte ptr [rdi + GB_PPU_FIFO_CNT], 8
    inc     byte ptr [rdi + GB_PPU_FETCH_X]
    mov     byte ptr [rdi + GB_PPU_FETCH_ST], 0
    jmp     .fifo_loop

.ff_calc_addr:
    movzx   r11d, byte ptr [rdi + GB_PPU_TILE_ID]
    test    r14d, 0x10
    jnz     1f
    movsx   r11d, r11b
    shl     r11d, 4
    add     r11d, 0x1000
    jmp     2f
1:  shl     r11d, 4
2:  cmp     byte ptr [rdi + GB_PPU_WIN_ACTIVE], 0
    jne     3f
    movzx   eax, byte ptr [rdi + GB_IO + IO_SCY]
    add     eax, r13d
    and     eax, 7
    shl     eax, 1
    add     r11d, eax
    ret
3:  movzx   eax, byte ptr [rdi + GB_WIN_LINE]
    and     eax, 7
    shl     eax, 1
    add     r11d, eax
    ret

.fifo_done:
    pop     r14
    pop     r13
    pop     r12
    pop     rbx
    ret
