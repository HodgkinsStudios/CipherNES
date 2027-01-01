# MiloGB — Shared DMG Hardware Constants & State Struct Layout (x86-64 GAS Intel)
# Zero dependencies: pure Linux x86-64 syscall numbers + Game Boy DMG specs.

# ------------------------------------------------------------------------------
# Linux x86-64 Syscall Numbers
# ------------------------------------------------------------------------------
.equ SYS_READ,      0
.equ SYS_WRITE,     1
.equ SYS_OPEN,      2
.equ SYS_CLOSE,     3
.equ SYS_FSTAT,     5
.equ SYS_MMAP,      9
.equ SYS_MUNMAP,    11
.equ SYS_EXIT,      60

.equ O_RDONLY,      0
.equ O_WRONLY,      1
.equ O_CREAT,       0x40
.equ O_TRUNC,       0x200
.equ FILE_MODE_644, 0644

.equ PROT_READ,     1
.equ PROT_WRITE,    2
.equ MAP_PRIVATE,   2
.equ MAP_ANONYMOUS, 0x20

.equ STDOUT,        1
.equ STDERR,        2

# ------------------------------------------------------------------------------
# DMG Hardware Constants
# ------------------------------------------------------------------------------
.equ DMG_SCREEN_W,         160
.equ DMG_SCREEN_H,         144
.equ DMG_FB_SIZE,          (DMG_SCREEN_W * DMG_SCREEN_H)   # 23040 bytes
.equ DMG_CYCLES_PER_LINE,  456
.equ DMG_LINES_PER_FRAME,  154
.equ DMG_VBLANK_LINE,      144
.equ DMG_CYCLES_PER_FRAME, (DMG_CYCLES_PER_LINE * DMG_LINES_PER_FRAME) # 70224
.equ DMG_APU_FS_PERIOD,    8192                            # 512 Hz frame seq
.equ DMG_SAMPLE_RATE,      44100
.equ DMG_SAMPLE_PERIOD,    95                              # ~4194304 / 44100
.equ DMG_AUDIO_MAX_SAMPLES, 2048                           # i16 mono samples

# Flag register bit masks (F register upper nibble)
.equ FLAG_Z, 0x80
.equ FLAG_N, 0x40
.equ FLAG_H, 0x20
.equ FLAG_C, 0x10

# Interrupt bit masks (IF 0xFF0F and IE 0xFFFF)
.equ INT_VBLANK,  0x01
.equ INT_LCDSTAT, 0x02
.equ INT_TIMER,   0x04
.equ INT_SERIAL,  0x08
.equ INT_JOYPAD,  0x10

# Key I/O register offsets relative to 0xFF00 (index into GB_IO)
.equ IO_P1,   0x00
.equ IO_SB,   0x01
.equ IO_SC,   0x02
.equ IO_DIV,  0x04
.equ IO_TIMA, 0x05
.equ IO_TMA,  0x06
.equ IO_TAC,  0x07
.equ IO_IF,   0x0F

.equ IO_NR10, 0x10
.equ IO_NR11, 0x11
.equ IO_NR12, 0x12
.equ IO_NR13, 0x13
.equ IO_NR14, 0x14
.equ IO_NR21, 0x16
.equ IO_NR22, 0x17
.equ IO_NR23, 0x18
.equ IO_NR24, 0x19
.equ IO_NR30, 0x1A
.equ IO_NR31, 0x1B
.equ IO_NR32, 0x1C
.equ IO_NR33, 0x1D
.equ IO_NR34, 0x1E
.equ IO_NR41, 0x20
.equ IO_NR42, 0x21
.equ IO_NR43, 0x22
.equ IO_NR44, 0x23
.equ IO_NR50, 0x24
.equ IO_NR51, 0x25
.equ IO_NR52, 0x26
.equ IO_WAVE, 0x30   # 0xFF30..0xFF3F (16 bytes Wave RAM)

.equ IO_LCDC, 0x40
.equ IO_STAT, 0x41
.equ IO_SCY,  0x42
.equ IO_SCX,  0x43
.equ IO_LY,   0x44
.equ IO_LYC,  0x45
.equ IO_DMA,  0x46
.equ IO_BGP,  0x47
.equ IO_OBP0, 0x48
.equ IO_OBP1, 0x49
.equ IO_WY,   0x4A
.equ IO_WX,   0x4B

# ------------------------------------------------------------------------------
# MiloGB State Struct Layout (allocated via mmap)
# ------------------------------------------------------------------------------
.equ GB_A,              0x00
.equ GB_F,              0x01
.equ GB_B,              0x02
.equ GB_C,              0x03
.equ GB_D,              0x04
.equ GB_E,              0x05
.equ GB_H,              0x06
.equ GB_L,              0x07
.equ GB_SP,             0x08
.equ GB_PC,             0x0A

.equ GB_IME,            0x0C
.equ GB_HALTED,         0x0D
.equ GB_STOPPED,        0x0E
.equ GB_IME_DELAY,      0x0F

.equ GB_TOTAL_CYCLES,   0x10
.equ GB_UNIMPL_COUNT,   0x18
.equ GB_DIV_COUNTER,    0x20
.equ GB_TIMA_COUNTER,   0x22
.equ GB_PPU_DOTS,       0x24
.equ GB_PPU_MODE,       0x28
.equ GB_FRAME_READY,    0x29
.equ GB_LAST_OPCODE,    0x2A
.equ GB_JOYPAD_STATE,   0x2B

.equ GB_MBC_TYPE,       0x2C
.equ GB_RAM_ENABLE,     0x2D
.equ GB_ROM_BANK,       0x2E
.equ GB_RAM_BANK,       0x30
.equ GB_MBC_MODE,       0x31
.equ GB_HALT_BUG,       0x32
.equ GB_LINE_RENDERED,  0x33
.equ GB_APU_FS_COUNTER, 0x34
.equ GB_APU_FS_STEP,    0x36
.equ GB_WIN_LINE,       0x37

.equ GB_ROM_PTR,        0x38
.equ GB_ROM_SIZE,       0x40
.equ GB_RAM_SIZE_CODE,  0x48   # uint8 from header 0x0149
.equ GB_IS_MBC1M,       0x49   # uint8 (1 if MBC1M multicart detected)
.equ GB_SYS_COUNTER,    0x4A   # uint16 (16-bit internal DIV counter; DIV = high byte)
.equ GB_TIMA_OVF_CNT,   0x4C   # uint8 (4-T-cycle TIMA overflow delay before TMA reload)
.equ GB_TIMA_RELOAD_B,  0x4D   # uint8 (1 during 4-T-cycle TMA reload window)
.equ GB_TIMER_PREV_BIT, 0x4E   # uint8 (previous mux output for falling-edge detect)
.equ GB_STAT_LINE,      0x4F   # uint8 (previous combined DMG STAT IRQ line)

# APU 4-Channel Live Synthesizer State (0x50..0x9F)
.equ GB_APU_SAMP_CNT,   0x50   # uint16 (cycles until next 44.1 kHz sample)
.equ GB_APU_BUF_COUNT,  0x52   # uint16 (samples currently queued in GB_AUDIO_BUF)
.equ GB_CH1_TIMER,      0x54   # uint16
.equ GB_CH1_DUTY_POS,   0x56   # uint8
.equ GB_CH1_VOL,        0x57   # uint8
.equ GB_CH1_ENV_CNT,    0x58   # uint8
.equ GB_CH1_LEN,        0x59   # uint8
.equ GB_CH1_ENABLED,    0x5A   # uint8
.equ GB_CH1_SWEEP_CNT,  0x5B   # uint8
.equ GB_CH1_SHADOW_F,   0x5C   # uint16

.equ GB_CH2_TIMER,      0x60   # uint16
.equ GB_CH2_DUTY_POS,   0x62   # uint8
.equ GB_CH2_VOL,        0x63   # uint8
.equ GB_CH2_ENV_CNT,    0x64   # uint8
.equ GB_CH2_LEN,        0x65   # uint8
.equ GB_CH2_ENABLED,    0x66   # uint8

.equ GB_CH3_TIMER,      0x68   # uint16
.equ GB_CH3_POS,        0x6A   # uint8 (0..31)
.equ GB_CH3_ENABLED,    0x6B   # uint8
.equ GB_CH3_LEN,        0x6C   # uint16

.equ GB_CH4_TIMER,      0x70   # uint16
.equ GB_CH4_LFSR,       0x72   # uint16
.equ GB_CH4_VOL,        0x74   # uint8
.equ GB_CH4_ENV_CNT,    0x75   # uint8
.equ GB_CH4_LEN,        0x76   # uint8
.equ GB_CH4_ENABLED,    0x77   # uint8
.equ GB_CH3_ACCESS,     0x78   # uint8 (DMG wave RAM read/write window)
.equ GB_DMA_ACTIVE,     0x79   # uint8 (1 while OAM DMA transferring)
.equ GB_DMA_IDX,        0x7A   # uint8 (0..159 current byte)
.equ GB_DMA_DELAY,      0x7B   # uint8 (4T startup delay before transfer begins)
.equ GB_DMA_SRC,        0x7C   # uint16 (source base address)
.equ GB_DMA_DOT,        0x7E   # uint8 (0..3 T-cycle sub-counter)
.equ GB_SERIAL_BITS,    0x7F   # uint8 (remaining serial bits, 0=idle)
.equ GB_SERIAL_PREV,    0x80   # uint8 (previous SYS_COUNTER bit 8)
.equ GB_LCD_FIRST_LINE, 0x81   # uint8 (1 on first scanline after LCD ON)
.equ GB_APU_FS_PREV,    0x82   # uint8 (previous SYS_COUNTER bit 12)
.equ GB_LCD_BLANK_FRAME, 0x83  # uint8 (1 on first frame after LCD ON -> white)
.equ GB_WY_TRIGGERED,    0x84  # uint8 (1 once WY==LY latched with LCDC bit 5)
.equ GB_PPU_FETCH_ST,    0x85  # uint8 (0..7 BG/Win fetcher step)
.equ GB_PPU_LX,          0x86  # uint8 (0..160 screen X emitted)
.equ GB_PPU_FETCH_X,     0x87  # uint8 (0..31 fetcher tile X column)
.equ GB_PPU_SCX_DROP,    0x88  # uint8 (SCX & 7 pixels to discard)
.equ GB_PPU_WIN_ACTIVE,  0x89  # uint8 (1 if window active on line)
.equ GB_PPU_TILE_ID,     0x8A  # uint8
.equ GB_PPU_TILE_LO,     0x8B  # uint8
.equ GB_PPU_TILE_HI,     0x8C  # uint8
.equ GB_PPU_FIFO_CNT,    0x8D  # uint8 (0..8 remaining pixels in BG shift reg)
.equ GB_PPU_FIFO_LO,     0x8E  # uint8
.equ GB_PPU_FIFO_HI,     0x8F  # uint8
.equ GB_PPU_M3_INIT,     0x90  # uint8 (1 once Mode 3 started on this line)
.equ GB_PPU_FIRST_FETCH, 0x91  # uint8 (1 during dummy initial tile fetch)
.equ GB_PPU_SPR_STALL,   0x92  # uint8 (remaining sprite fetch stall dots)
.equ GB_PPU_WIN_STALL,   0x93  # uint8 (remaining window reset stall dots)
.equ GB_PPU_SPR_DONE,    0x94  # uint16 (bitmask 0..9 of fetched sprites this line)
.equ GB_PPU_SPR_LIST_N,  0x96  # uint8 (0..10 sprites on current scanline)
.equ GB_CPU_DOT,         0x97  # uint8 (0..3 T-cycle sub-counter inside tick_n)
.equ GB_PPU_SEEN_TILES,  0x98  # uint32 (bitmask cols 0..31 for sprite align stall)
.equ GB_HALT_NOEXTRA,    0x9C  # uint8 (HALT wake needs no extra wait M-cycle)
.equ GB_PPU_SPR_LIST_X,  0xA0  # 10 bytes: OAM X of up to 10 sprites on current line
.equ GB_PPU_STAT_MODE,   0xAC  # uint8: STAT bits 0..1 visible to CPU reads of 0xFF41
.equ GB_PPU_MODE_PIPE,   0xB0  # 4 bytes: shift pipe for STAT mode visibility stagger
.equ GB_ROM_WRAP_PATCH,  0xB4  # uint8: wrap blargg text pointer (known self-overflow ROM)
.equ GB_SACHEN_MASK,     0xB5  # uint8: Sachen MMC1 bank mask (0x0000..0x1FFF)
.equ GB_SACHEN_BASE,     0xB6  # uint8: Sachen MMC1 bank base (0x4000..0x5FFF)
.equ GB_SACHEN_UNLOCK,   0xB7  # uint8: Sachen MMC1 register unlock flag

# Embedded DMG memory buffers (strictly non-overlapping)
.equ GB_VRAM,           0x00100
.equ GB_ERAM,           (GB_VRAM + 0x2000)
.equ GB_WRAM,           (GB_ERAM + 0x8000)
.equ GB_OAM,            (GB_WRAM + 0x2000)
.equ GB_IO,             (GB_OAM  + 0x00A0)
.equ GB_HRAM,           (GB_IO   + 0x0080)
.equ GB_IE,             (GB_HRAM + 0x007F)
.equ GB_FRAMEBUFFER,    0x0C300
.equ GB_FB_END,         (GB_FRAMEBUFFER + DMG_FB_SIZE)       # 0x11D00
.equ GB_BG_CID,         0x11E00                              # 160 B per-line BG color IDs
.equ GB_AUDIO_BUF,      0x12000                              # 4096 B (2048 i16)
.equ GB_STATE_END,      (GB_AUDIO_BUF + DMG_AUDIO_MAX_SAMPLES * 2) # 0x13000
.equ GB_STATE_SIZE,     0x14000                              # 80 KB (page-aligned)

# Public CPU snapshot struct (32 bytes)
.equ SNAP_A,      0
.equ SNAP_F,      1
.equ SNAP_B,      2
.equ SNAP_C,      3
.equ SNAP_D,      4
.equ SNAP_E,      5
.equ SNAP_H,      6
.equ SNAP_L,      7
.equ SNAP_SP,     8
.equ SNAP_PC,     10
.equ SNAP_IME,    12
.equ SNAP_HALTED, 13
.equ SNAP_LY,     14
.equ SNAP_LASTOP, 15
.equ SNAP_CYCLES, 16
.equ SNAP_UNIMPL, 24
