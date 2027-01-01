#ifndef MILOGB_H
#define MILOGB_H

/*
 * MiloGB Core Public ABI Reference Header (libmilogb.so) — v0.1.0
 * -----------------------------------------------------------------------------
 * Pure x86-64 GAS assembly, ZERO external dependencies (no libc).
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MILOGB_SCREEN_W    160
#define MILOGB_SCREEN_H    144
#define MILOGB_SAMPLE_RATE 44100

typedef struct MiloGB MiloGB;

typedef struct MiloGBCpuState {
    uint8_t  a;
    uint8_t  f;
    uint8_t  b;
    uint8_t  c;
    uint8_t  d;
    uint8_t  e;
    uint8_t  h;
    uint8_t  l;
    uint16_t sp;
    uint16_t pc;
    uint8_t  ime;
    uint8_t  halted;
    uint8_t  ly;
    uint8_t  last_opcode;
    uint64_t total_cycles;
    uint64_t unimpl_count;
} MiloGBCpuState;

const char    *milogb_get_version(void);
MiloGB        *milogb_create(void);
void           milogb_destroy(MiloGB *gb);
void           milogb_reset(MiloGB *gb);
int            milogb_load_rom(MiloGB *gb, const uint8_t *data, size_t size);
uint32_t       milogb_step(MiloGB *gb);
uint32_t       milogb_run_frame(MiloGB *gb);
const uint8_t *milogb_get_framebuffer(MiloGB *gb);
uint32_t       milogb_get_audio_samples(MiloGB *gb, int16_t *out, uint32_t max_samples);
void           milogb_set_joypad(MiloGB *gb, uint8_t active_low_mask);
void           milogb_get_cpu_state(MiloGB *gb, MiloGBCpuState *out);
uint8_t        milogb_get_memory_byte(MiloGB *gb, uint16_t addr);
void           milogb_set_memory_byte(MiloGB *gb, uint16_t addr, uint8_t val);
uint8_t        milogb_get_mbc_type(MiloGB *gb);
uint64_t       milogb_get_total_cycles(MiloGB *gb);
uint32_t       milogb_get_state_size(void);
int            milogb_save_state(MiloGB *gb, void *out_buf, uint32_t size);
int            milogb_load_state(MiloGB *gb, const void *in_buf, uint32_t size);

#ifdef __cplusplus
}
#endif

#endif /* MILOGB_H */
