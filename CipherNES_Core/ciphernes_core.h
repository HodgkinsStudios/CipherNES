#pragma once
#include <cstdint>
#include "rom_load_diagnostic.h"

  #define CIPHERNES_API extern "C" __attribute__((visibility("default")))

// Opaque handle to the emulator core
typedef struct CIPHERNES_Handle CIPHERNES_Handle;

// API versioning
// Increment CIPHERNES_API_VERSION whenever you change any exported function signature
// or exported struct layout.
#define CIPHERNES_API_VERSION 26
#define CIPHERNES_STATE_VERSION 34

// Buttons bitmask (per controller port)
enum CIPHERNES_Button : uint8_t {
    CIPHERNES_BTN_A      = 0x80,
    CIPHERNES_BTN_B      = 0x40,
    CIPHERNES_BTN_SELECT = 0x20,
    CIPHERNES_BTN_START  = 0x10,
    CIPHERNES_BTN_UP     = 0x08,
    CIPHERNES_BTN_DOWN   = 0x04,
    CIPHERNES_BTN_LEFT   = 0x02,
    CIPHERNES_BTN_RIGHT  = 0x01,
};

// Lifecycle
CIPHERNES_API CIPHERNES_Handle* ciphernes_create();
CIPHERNES_API void          ciphernes_destroy(CIPHERNES_Handle* h);

// Version
CIPHERNES_API int           ciphernes_get_api_version();
CIPHERNES_API const char*   ciphernes_get_core_version_string();

// ROM / reset
CIPHERNES_API int  ciphernes_load_rom(CIPHERNES_Handle* h, const char* nes_file_path); // returns 1 on success
// Advanced laboratory operation: stable-power virtual-only cartridge
// replacement, not physical hardware swapping. The host must suspend the
// running machine and obtain explicit confirmation. A successful replacement
// preserves the motherboard and starts a fresh strict target cartridge bus.
// Existing save-state/movie formats cannot represent this event.
enum CIPHERNES_VirtualSwapStatus {
    CIPHERNES_SWAP_UNSUPPORTED=0, CIPHERNES_SWAP_READY=1,
    CIPHERNES_SWAP_FINISH_INSTRUCTION=2, CIPHERNES_SWAP_NOT_RAM=3,
    CIPHERNES_SWAP_BUS_BUSY=4, CIPHERNES_SWAP_INVALID_TARGET=5,
    CIPHERNES_SWAP_PERSISTENCE_FAILED=6, CIPHERNES_SWAP_BACKING_CONFLICT=7
};
CIPHERNES_API int ciphernes_virtual_swap_status(const CIPHERNES_Handle*);
CIPHERNES_API int ciphernes_virtual_swap_active(const CIPHERNES_Handle*);
// Target is fully validated first, then at most 24 real master dots may
// finish the current RAM-resident instruction. advanced_dots reports actual
// emulation performed, also on an unsuccessful boundary attempt.
// Returns READY only when replacement committed.
CIPHERNES_API int ciphernes_virtual_swap_cartridge(CIPHERNES_Handle*,const char* target_path,uint32_t* advanced_dots);
CIPHERNES_API const char* ciphernes_virtual_swap_status_text(int status);

// Loads a complete iNES/NES 2.0 image directly from caller-owned memory. The core
// copies all required bytes before returning. virtual_path is used only as the
// display/save identity (for example, an original .gb path); no persistent .nes file is kept.
CIPHERNES_API int  ciphernes_load_rom_image(CIPHERNES_Handle* h, const uint8_t* image_data, uint32_t image_bytes, const char* virtual_path);
// Additive API: reports only the last single-image file/memory load attempt.
// Returns 0 for null arguments, otherwise 1 (including successful loads).
CIPHERNES_API int ciphernes_get_last_rom_load_diagnostic(const CIPHERNES_Handle* h, CIPHERNES_RomLoadDiagnostic* out);
CIPHERNES_API const char* ciphernes_rom_load_code_text(uint32_t code);
CIPHERNES_API void ciphernes_unload_rom(CIPHERNES_Handle* h);

// Isolated ordinary-cartridge session. Requires a fresh strict Legacy-clock handle.
CIPHERNES_API int ciphernes_movie_load_private(CIPHERNES_Handle*,const uint8_t*,uint32_t);
CIPHERNES_API int ciphernes_movie_load_private_seeded(CIPHERNES_Handle*,const uint8_t*,uint32_t,const uint8_t*,uint32_t);
CIPHERNES_API uint32_t ciphernes_movie_battery_size(CIPHERNES_Handle*);
CIPHERNES_API int ciphernes_movie_battery(CIPHERNES_Handle*,uint8_t*,uint32_t,int restore);
CIPHERNES_API uint64_t ciphernes_movie_poll_count(CIPHERNES_Handle*);
// Soft reset = like pressing reset button; Hard reset = power-cycle-ish
CIPHERNES_API void ciphernes_reset_soft(CIPHERNES_Handle* h);
CIPHERNES_API void ciphernes_reset_hard(CIPHERNES_Handle* h);

// Optional exact-image workarounds. OFF by default. A change affecting the
// currently loaded cartridge power-cycles it; all unlisted cartridges are untouched.
// Strict and assisted snapshots for a matched cartridge are not interchangeable.
CIPHERNES_API int ciphernes_get_compatibility_mode(const CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_set_compatibility_mode(CIPHERNES_Handle* h, int enabled);
CIPHERNES_API int ciphernes_active_compatibility_profile(const CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_compatibility_entry_count();
CIPHERNES_API const char* ciphernes_compatibility_entry_title(int index);
CIPHERNES_API const char* ciphernes_compatibility_entry_description(int index);

// CPU SRAM contents are undefined at physical power-on. Select a deterministic
// profile for the next cartridge install or hard reset. Soft reset preserves RAM.
// Auto selects a verified exact-image cold-start profile, otherwise the
// measured Famicom-style approximation. Explicit profiles override auto.
enum CIPHERNES_RamPowerProfile : int {
    CIPHERNES_RAM_POWER_AUTO = -1,
    CIPHERNES_RAM_POWER_ZERO = 0,
    CIPHERNES_RAM_POWER_FAMICOM_PATTERN = 1
};
CIPHERNES_API int ciphernes_set_power_on_ram_profile(CIPHERNES_Handle* h, int profile);

// Cold CPU/PPU crystal-phase profiles. Legacy is the deterministic historical
// default. Four measured NTSC home-console alignments are experimental and
// require a strict ordinary NROM/CNROM iNES or NES2 cartridge and standard/absent
// NES-001 pads. Select only while unloaded. No save-state/movie/rewind/reset
// serialization exists for the subdot profile: cold reload or select Legacy.
enum CIPHERNES_NtscClockAlignment : int {
    CIPHERNES_CLOCK_LEGACY=0, CIPHERNES_CLOCK_POSITION_0=1,
    CIPHERNES_CLOCK_POSITION_1=2, CIPHERNES_CLOCK_POSITION_2=3,
    CIPHERNES_CLOCK_POSITION_3=4, CIPHERNES_CLOCK_REFERENCE=5
};
CIPHERNES_API int ciphernes_set_ntsc_clock_alignment(CIPHERNES_Handle* h,int mode);
// Independent cold reference fixture variables. This is NOT a named hardware
// revision or a claim of physical behavior for arbitrary combinations.
// subdot 0..3, release lead extra 0..2 dots (base six), first GET and row-copy
// trait 0/1. Same cold/media/peripheral/fault guards as measured presets.
struct CIPHERNES_NtscClockConfig { uint8_t subdot,extra_lead_dots,first_get,oam_row_copies; };
CIPHERNES_API int ciphernes_set_ntsc_clock_reference(CIPHERNES_Handle*,const CIPHERNES_NtscClockConfig*);
// Returns 1 for a selected measured/reference configuration, 0 for Legacy.
CIPHERNES_API int ciphernes_get_ntsc_clock_config(const CIPHERNES_Handle*,CIPHERNES_NtscClockConfig*);
CIPHERNES_API int ciphernes_get_ntsc_clock_alignment(const CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_active_ntsc_clock_alignment(const CIPHERNES_Handle* h);
// A guarded forecast mismatch stops the measured session. run_frame returns 0
// and no more emulation is performed until cold reload; never falls back silently.
CIPHERNES_API int ciphernes_ntsc_clock_fault(const CIPHERNES_Handle* h);
CIPHERNES_API const char* ciphernes_ntsc_clock_alignment_name(int mode);


// Expansion keyboard: select after ROM load. Rows 0-8, bits 0-3 column 0,
// bits 4-7 column 1. Set a bit to press that matrix position.
CIPHERNES_API int ciphernes_set_family_keyboard_connected(CIPHERNES_Handle* h, int connected);
CIPHERNES_API int ciphernes_get_family_keyboard_connected(CIPHERNES_Handle* h);
// Tape commands: 0 stop, 1 play, 2 record (append only), 3 rewind, 4 end, 5 new, 6 eject.
CIPHERNES_API int ciphernes_tape_command(CIPHERNES_Handle* h,int command);
CIPHERNES_API int ciphernes_tape_mode(CIPHERNES_Handle* h); // -1 no tape; 0 stopped; 1 play; 2 record
CIPHERNES_API uint64_t ciphernes_tape_position(CIPHERNES_Handle* h);
CIPHERNES_API uint64_t ciphernes_tape_length(CIPHERNES_Handle* h);
CIPHERNES_API uint32_t ciphernes_tape_rate(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_tape_seek(CIPHERNES_Handle* h,uint64_t ticks);
CIPHERNES_API uint32_t ciphernes_tape_export(CIPHERNES_Handle* h,uint8_t* out,uint32_t cap);
CIPHERNES_API int ciphernes_tape_import(CIPHERNES_Handle* h,const uint8_t* in,uint32_t size);
CIPHERNES_API int ciphernes_set_family_keyboard_row(CIPHERNES_Handle* h, int row, uint8_t pressed);

// Famicom Disk System controls. Side indices are zero-based: disk 1 side A=0,
// disk 1 side B=1, disk 2 side A=2, etc. current_side returns -1 if ejected.
CIPHERNES_API int ciphernes_is_fds(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_fds_get_side_count(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_fds_get_current_side(CIPHERNES_Handle* h);
CIPHERNES_API void ciphernes_fds_eject(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_fds_insert_next_side(CIPHERNES_Handle* h);
// Inject a valid EAN-8 / UPC-A / EAN-13 barcode into a loaded Datach
// (mapper 157) cartridge. Returns 1 only on successful input acceptance.
CIPHERNES_API int ciphernes_queue_datach_barcode(CIPHERNES_Handle* h, const char* digits);
// Mapper 188 microphone assembly: pressed bit 0=A, bit 1=B; adc_level is 0 or 1.
// The host supplies the digitized signal, not PCM. Returns 0 on other boards.
CIPHERNES_API int ciphernes_has_karaoke_input(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_set_karaoke_input(CIPHERNES_Handle* h, uint8_t pressed, int adc_level);

// Timing
// Explicit console timing: 0 = NTSC, 1 = PAL, 2 = Dendy.
CIPHERNES_API int ciphernes_set_timing_region(CIPHERNES_Handle* h, int region);
CIPHERNES_API int ciphernes_get_timing_region(CIPHERNES_Handle* h);
// Legacy PAL-only functions retain their original 0/1 contract.
// Returns 0 if a ROM is already loaded or the profile is invalid.
CIPHERNES_API int ciphernes_set_pal_timing(CIPHERNES_Handle* h, int pal);
CIPHERNES_API int ciphernes_get_pal_timing(CIPHERNES_Handle* h);
CIPHERNES_API double ciphernes_get_nominal_frame_rate(CIPHERNES_Handle* h);
// Run until a full frame is produced (PPU frame_complete). Returns number of master ticks executed.
CIPHERNES_API uint64_t ciphernes_run_frame(CIPHERNES_Handle* h);
// Experimental kiosk path; never interpreted as an ordinary NES cartridge.
CIPHERNES_API int ciphernes_demoboy_supported();
CIPHERNES_API int ciphernes_demoboy_active(const CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_demoboy_flush(CIPHERNES_Handle* h);
CIPHERNES_API void ciphernes_demoboy_set_dip(CIPHERNES_Handle* h,uint8_t dip);
CIPHERNES_API int ciphernes_load_demoboy(CIPHERNES_Handle* h,const uint8_t* firmware,uint32_t firmwareBytes,const uint8_t* gb,uint32_t gbBytes,const char* saveDirectory);

// Atomically applies both controller states and executes exactly one frame.
// This is the preferred deterministic stepping primitive for automation and headless hosts.
CIPHERNES_API uint64_t ciphernes_run_frame_with_input(CIPHERNES_Handle* h, uint8_t port1_buttons, uint8_t port2_buttons);

// FM2/movie stepping: hold both pad states until the next vblank boundary,
// aligned to the next CPU bus cycle. The first cold frame is partial. This
// does not change the normal rendering-frame API or save-state format.
// Returns 0 for an invalid/unloaded/non-cartridge session.
CIPHERNES_API uint64_t ciphernes_run_vblank_frame_with_input(CIPHERNES_Handle* h, uint8_t port1_buttons, uint8_t port2_buttons);

// Input
// Zapper replaces the standard controller on the selected port (0 or 1).
// Native PPU coordinates; invalid coordinates mean off-screen. Trigger is 0/1.
// Production Vaus paddle: ports 0/1 NES, 2 Famicom expansion.
// position is nominal raw 9-bit counter (0..511), not a screen coordinate.
// Extended input slots: 0/1 front port 1/2 (D0), 2/3 expansion D1
// of $4016/$4017. PartyTap and Hori Track attach to expansion slot 3.
// The numeric IDs are stable and independent of NES 2.0 header identifiers.
enum CIPHERNES_InputDevice : uint8_t {
 CIPHERNES_INPUT_NONE=0,CIPHERNES_INPUT_SNES_PAD=1,CIPHERNES_INPUT_SNES_MOUSE=2,
 CIPHERNES_INPUT_HYPERCLICK=3,CIPHERNES_INPUT_SUBOR_MOUSE=4,CIPHERNES_INPUT_MACRO_WINNERS=5,
 CIPHERNES_INPUT_MEGA_BOOK=6,CIPHERNES_INPUT_YUXING_MOUSE=7,CIPHERNES_INPUT_HORI_TRACK=8,
 CIPHERNES_INPUT_PARTY_TAP=9,CIPHERNES_INPUT_MIRACLE_PIANO=10,
 CIPHERNES_INPUT_PS2_LEFT90=14,CIPHERNES_INPUT_PS2_RIGHT90=15,CIPHERNES_INPUT_PS2_INVERT_X=16
};
// SNES pad bits 15..4 are B,Y,Select,Start,Up,Down,Left,Right,A,X,L,R.
CIPHERNES_API int ciphernes_set_extended_input_device(CIPHERNES_Handle*,int slot,int device);
CIPHERNES_API int ciphernes_get_extended_input_device(CIPHERNES_Handle*,int slot);
CIPHERNES_API int ciphernes_set_extended_pad(CIPHERNES_Handle*,int slot,uint16_t buttons);
// Relative movement since the previous poll; buttons bit0 left, bit1 right.
CIPHERNES_API int ciphernes_add_pointer_motion(CIPHERNES_Handle*,int slot,int dx,int dy,int buttons);
CIPHERNES_API int ciphernes_set_pointer_options(CIPHERNES_Handle*,int slot,int lowSpeed,int leftRotation,int trackId);
CIPHERNES_API int ciphernes_get_pointer_options(CIPHERNES_Handle*,int slot,int*lowSpeed,int*leftRotation,int*trackId);
CIPHERNES_API int ciphernes_set_party_tap(CIPHERNES_Handle*,uint8_t buttons);
// MIDI stream to/from the virtual Miracle keyboard. No proprietary audio samples.
CIPHERNES_API int ciphernes_piano_write_midi(CIPHERNES_Handle*,const uint8_t*,uint32_t count);
CIPHERNES_API uint32_t ciphernes_piano_read_midi(CIPHERNES_Handle*,uint8_t*,uint32_t capacity);
CIPHERNES_API int ciphernes_piano_note(CIPHERNES_Handle*,int note,int velocity);
CIPHERNES_API int ciphernes_piano_panel_button(CIPHERNES_Handle*,int button,int pressed);
CIPHERNES_API int ciphernes_piano_control(CIPHERNES_Handle*,int controller,int value);
CIPHERNES_API int ciphernes_default_input_device(CIPHERNES_Handle*);
// Famicom Vaus expansion: 0 single/none, 1 production daisy chain,
// 2 software-characterized prototype. Port 3 addresses second expansion knob.
CIPHERNES_API int ciphernes_set_vaus_chain_mode(CIPHERNES_Handle*,int mode);
CIPHERNES_API int ciphernes_get_vaus_chain_mode(CIPHERNES_Handle*);
CIPHERNES_API int ciphernes_get_vaus_connected(CIPHERNES_Handle*,int port);
CIPHERNES_API int ciphernes_set_vaus_connected(CIPHERNES_Handle* h, int port, int connected);
CIPHERNES_API int ciphernes_set_vaus_input(CIPHERNES_Handle* h, int port, int position, int trigger);
CIPHERNES_API int ciphernes_set_zapper_connected(CIPHERNES_Handle* h, int port, int connected);
CIPHERNES_API int ciphernes_set_zapper_input(CIPHERNES_Handle* h, int port, int x, int y, int trigger);

// Power Pad ports 0/1; Family Trainer expansion port 2.
// 12-bit physical sensor mask (bit 0 = sensor 1).
CIPHERNES_API int ciphernes_set_power_pad_connected(CIPHERNES_Handle* h, int port, int connected);
CIPHERNES_API int ciphernes_set_power_pad_input(CIPHERNES_Handle* h, int port, uint16_t pressed);
CIPHERNES_API int ciphernes_get_power_pad_connected(CIPHERNES_Handle* h, int port);

// Explicit controller I/O model. Nondefault home-console wiring is NTSC
// only and selected before loading a cartridge; no analog circuit claim.
enum CIPHERNES_ConsoleModel { CIPHERNES_CONSOLE_NES001=0,CIPHERNES_CONSOLE_NES101=1,CIPHERNES_CONSOLE_HVC001=2 };
CIPHERNES_API int ciphernes_set_console_model(CIPHERNES_Handle*,int model);
CIPHERNES_API int ciphernes_get_console_model(const CIPHERNES_Handle*);
CIPHERNES_API int ciphernes_set_four_score(CIPHERNES_Handle*,int connected);
CIPHERNES_API int ciphernes_get_four_score(const CIPHERNES_Handle*);
CIPHERNES_API int ciphernes_set_standard_pad_connected(CIPHERNES_Handle*,int port,int connected);
CIPHERNES_API int ciphernes_get_standard_pad_connected(const CIPHERNES_Handle*,int port);
CIPHERNES_API int ciphernes_set_famicom_microphone(CIPHERNES_Handle*,int pressed);
CIPHERNES_API int ciphernes_has_nondefault_controller_hardware(const CIPHERNES_Handle*);
// controller_port: 0 or 1, and 2 or 3 when Four Score is connected
// buttons: bitmask using CIPHERNES_Button
CIPHERNES_API void ciphernes_set_controller(CIPHERNES_Handle* h, int controller_port, uint8_t buttons);

// Vs. UniSystem cabinet inputs: DIP switches 1-8 in bits 0-7, coin contact
// mask 0..3 (one coin normally mask 1), service contact 0/1. Host supplies
// contact duration (approximately 40-70 ms for a coin); call again to release.
// These external levels survive console reset and state loads, but reset on
// successful new cartridge load/unload. Returns 0 for invalid/non-Vs. sessions.
CIPHERNES_API int ciphernes_set_vs_cabinet_inputs(CIPHERNES_Handle* h, uint8_t dips, int coin_contacts, int service);
// Cabinet output latch level (0/1), or -1 when no Vs. cabinet is loaded.
// This is the electrical output, not a mechanical or host coin count.
CIPHERNES_API int ciphernes_get_vs_coin_line(CIPHERNES_Handle* h);

// Exact original stored-image SHA-256 for a recognized active Vs. cabinet.
// Null for other sessions or Game Genie entry; pointer valid until ROM replacement.
CIPHERNES_API const char* ciphernes_get_vs_cabinet_sha256(CIPHERNES_Handle* h);

// Video
// Returns pointer to 256*240 ARGB32 pixels owned by the core (valid until destroy).
CIPHERNES_API const uint32_t* ciphernes_get_framebuffer(CIPHERNES_Handle* h);
// Optional cartridge-mounted display (separate from the NES PPU). Return
// required RGB565 pixel count, 0 when no such accessory. A short/null
// buffer is a size query; no pixels are copied. Physical LED mask is active-high.
CIPHERNES_API uint32_t ciphernes_copy_accessory_lcd(CIPHERNES_Handle* h,uint16_t* pixels,uint32_t capacity,
                                                   uint16_t* width,uint16_t* height,uint8_t* lit_led_mask);
// Optional NTSC presentation; returns native RGB when unsupported or unavailable.
// Host-only RGB presentation; 192/1536 raw RGB bytes, or size 0 to disable.
CIPHERNES_API int ciphernes_set_custom_palette(CIPHERNES_Handle* h, const uint8_t* rgb, uint32_t size);
CIPHERNES_API const uint32_t* ciphernes_get_rgb_presentation_framebuffer(CIPHERNES_Handle* h);
// Presentation-only sprites; no extra PPU hardware or mapper bus cycles.
CIPHERNES_API void ciphernes_enable_sprite_limit_removal(CIPHERNES_Handle* h, int enabled);
CIPHERNES_API int ciphernes_sprite_limit_removal_supported(CIPHERNES_Handle* h);
CIPHERNES_API void ciphernes_enable_composite_video(CIPHERNES_Handle* h, int enabled);
CIPHERNES_API const uint32_t* ciphernes_get_composite_framebuffer(CIPHERNES_Handle* h);

// Audio
// Configure output sample rate (e.g. 44100). Call after create and whenever you change rate.
CIPHERNES_API void ciphernes_set_audio_sample_rate(CIPHERNES_Handle* h, double sample_rate_hz);

// Faster, UI-friendly block pull in signed 16-bit PCM (mono).
// Returns number of samples written.
CIPHERNES_API int ciphernes_take_audio_samples_i16(CIPHERNES_Handle* h, int16_t* out_samples, int max_samples);

// Enable/disable audio generation (useful during rewind/fast-forward).
CIPHERNES_API void ciphernes_set_audio_enabled(CIPHERNES_Handle* h, int enabled);
CIPHERNES_API void ciphernes_set_apu_channel_mask(CIPHERNES_Handle* h, uint8_t mask);

// Save-states (required for rewind, save slots, TAS workflows)
// Query required size (bytes) for the current ROM state.
CIPHERNES_API uint32_t ciphernes_get_state_size(CIPHERNES_Handle* h);
// Writes a full state into out_state (capacity = out_capacity). Returns bytes written, or 0 on failure.
CIPHERNES_API uint32_t ciphernes_save_state_transient(CIPHERNES_Handle* h, uint8_t* out_state, uint32_t out_capacity);
CIPHERNES_API uint32_t ciphernes_save_state(CIPHERNES_Handle* h, uint8_t* out_state, uint32_t out_capacity);
// Loads a full state from state bytes. Returns 1 on success.
CIPHERNES_API int      ciphernes_load_state(CIPHERNES_Handle* h, const uint8_t* state, uint32_t state_size);
// State format version (changes when the binary format changes)
// Cheats / patches
// Provide Game Genie codes (6 or 8 chars). Returns number of codes successfully parsed/applied.
// Select the installed MMC3 IRQ silicon revision for mapper 4 cartridges.
// 0: Sharp MMC3B/C (reload zero can IRQ each clock).
// 1: NEC/MMC3A-style (IRQ on nonzero->zero or manual reload only).
// NES 2.0 submappers 1 (MMC6) and 4 select alternate IRQ automatically; iNES 1.0 has no
// revision metadata, so callers can explicitly override its default.
// Returns 0 for cartridges not using mapper 4.
CIPHERNES_API int ciphernes_set_mmc3_alternate_irq_revision(CIPHERNES_Handle* h, int alternate);

CIPHERNES_API int  ciphernes_set_game_genie_codes(CIPHERNES_Handle* h, const char** codes_utf8, int count);
CIPHERNES_API void ciphernes_clear_game_genie(CIPHERNES_Handle* h);
// Additive API: validate a ROMDUMP Game Genie image and start an optional
// hardware boot overlay on an already loaded cartridge. No firmware is bundled.
CIPHERNES_API int ciphernes_validate_game_genie_boot_rom(const uint8_t* image, uint32_t size);
CIPHERNES_API int ciphernes_begin_game_genie_boot(CIPHERNES_Handle* h,const uint8_t* image,uint32_t size);
// 0 = normal boot, 1 = firmware menu, 2 = passthrough session.
CIPHERNES_API int ciphernes_game_genie_boot_stage(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_game_genie_boot_code_count(CIPHERNES_Handle* h);


// Info

// NSF/NSFe NTSC. Metadata pointers remain valid until the next load/unload.
CIPHERNES_API int ciphernes_is_nsf(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_get_track_count(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_get_track(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_get_default_track(CIPHERNES_Handle* h);
CIPHERNES_API const char* ciphernes_nsf_get_metadata(CIPHERNES_Handle* h,int field);
CIPHERNES_API int ciphernes_nsf_select_track(CIPHERNES_Handle* h,int one_based);
CIPHERNES_API void ciphernes_nsf_stop(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_is_stopped(CIPHERNES_Handle* h);
CIPHERNES_API double ciphernes_nsf_elapsed(CIPHERNES_Handle* h);
CIPHERNES_API uint64_t ciphernes_nsf_play_calls(CIPHERNES_Handle* h);
CIPHERNES_API uint64_t ciphernes_nsf_completed_calls(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_peek(CIPHERNES_Handle* h,uint16_t address);

CIPHERNES_API int ciphernes_nsf_channel_level(CIPHERNES_Handle* h,int channel);

// NSF-only timing: play_hz=0 uses header cadence; sample rate is independent of game audio.
CIPHERNES_API int ciphernes_nsf_set_timing(CIPHERNES_Handle* h,double cpu_hz,double play_hz);
CIPHERNES_API double ciphernes_nsf_get_clock(CIPHERNES_Handle* h);
CIPHERNES_API double ciphernes_nsf_get_play_rate(CIPHERNES_Handle* h);
CIPHERNES_API double ciphernes_nsf_get_original_play_rate(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_set_sample_rate(CIPHERNES_Handle* h,double sample_hz);

// Extended metadata: 1=NSF1, 2=returning-routine NSF2, 3=NSFe. Durations in ms, -1=unspecified.
CIPHERNES_API int ciphernes_nsf_format(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_expansion_mask(CIPHERNES_Handle* h);
CIPHERNES_API const char* ciphernes_nsf_track_label(CIPHERNES_Handle* h,int track);
CIPHERNES_API int ciphernes_nsf_track_duration(CIPHERNES_Handle* h,int track,int fade);
// Cooperative seeking by deterministic replay, budget in emulated frames. Step returns 1 when finished.
CIPHERNES_API int ciphernes_nsf_seek_begin(CIPHERNES_Handle* h,double seconds);
CIPHERNES_API int ciphernes_nsf_seek_step(CIPHERNES_Handle* h,int frames);
CIPHERNES_API void ciphernes_nsf_seek_cancel(CIPHERNES_Handle* h);
// Channels 0-4 base APU, 5-10 expansion chips in NSF flag order (one bus/chip).
CIPHERNES_API int ciphernes_nsf_mix_channel(CIPHERNES_Handle* h,int ch,float gain,float pan);
CIPHERNES_API int ciphernes_nsf_mix_solo(CIPHERNES_Handle* h,int ch);
CIPHERNES_API void ciphernes_nsf_mix_stereo(CIPHERNES_Handle* h,int enabled);
CIPHERNES_API void ciphernes_nsf_mix_restore(CIPHERNES_Handle* h);
// Interleaved LR samples, capacity and return value count int16 samples, not frames.
CIPHERNES_API int ciphernes_nsf_take_stereo(CIPHERNES_Handle* h,int16_t* out,int maxSamples);
CIPHERNES_API int ciphernes_nsf_scope(CIPHERNES_Handle* h,int ch,float* out,int cap);
CIPHERNES_API void ciphernes_nsf_capture_stems(CIPHERNES_Handle* h,int enabled);
CIPHERNES_API int ciphernes_nsf_take_stem(CIPHERNES_Handle* h,int ch,int16_t* out,int cap);
CIPHERNES_API CIPHERNES_Handle* ciphernes_nsf_clone(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_apu_register(CIPHERNES_Handle* h,int address);
CIPHERNES_API void ciphernes_nsf_log_writes(CIPHERNES_Handle* h,int enabled);
CIPHERNES_API int ciphernes_nsf_write_count(CIPHERNES_Handle* h);
CIPHERNES_API int ciphernes_nsf_write_event(CIPHERNES_Handle* h,int i,uint64_t* tick,uint16_t* addr,uint8_t* val);

// Vs. DualSystem API (v21): separate handle, two synchronized CPUs/PPUs/APUs.
// Side 0 is the canonical primary, side 1 secondary, regardless of load order.
// Only verified complete original pairs are accepted. No filename inference.
// Calls for a handle must be serialized by its owner (as for single consoles).
typedef struct CIPHERNES_VsDualHandle CIPHERNES_VsDualHandle;
struct CIPHERNES_VsDualInput {
    uint8_t port1, port2; // CIPHERNES_Button masks
    uint8_t dips;        // all eight physical DIP contacts
    uint8_t coin_contacts; // 0..3, one bit per contact
    uint8_t service;    // 0 or 1
};
static_assert(sizeof(CIPHERNES_VsDualInput)==5,"paired input ABI");
CIPHERNES_API CIPHERNES_VsDualHandle* ciphernes_vs_dual_create();
CIPHERNES_API void ciphernes_vs_dual_destroy(CIPHERNES_VsDualHandle* h);
CIPHERNES_API void ciphernes_vs_dual_unload(CIPHERNES_VsDualHandle* h);
CIPHERNES_API int ciphernes_vs_dual_is_loaded(CIPHERNES_VsDualHandle* h);
// Both originals copied into private immutable storage; failure preserves current pair.
CIPHERNES_API int ciphernes_vs_dual_load_pair(CIPHERNES_VsDualHandle* h,const char* a,const char* b);
CIPHERNES_API int ciphernes_vs_dual_load_pair_images(CIPHERNES_VsDualHandle* h,const uint8_t* a,uint32_t na,const uint8_t* b,uint32_t nb);
// Borrowed string/pixel pointers invalidated by successful load/restore/unload/destroy.
// Explicit combined NES 2.0 type-5 image, or file. Transactional load.
CIPHERNES_API int ciphernes_vs_dual_load_combined_image(CIPHERNES_VsDualHandle* h,const uint8_t* image,uint32_t size);
CIPHERNES_API int ciphernes_vs_dual_load_combined(CIPHERNES_VsDualHandle* h,const char* path);
CIPHERNES_API const char* ciphernes_vs_dual_get_sha256(CIPHERNES_VsDualHandle* h,unsigned side);
// All contacts sampled for the next synchronized frame. Returns master dots or 0 on failure.
// Invalid arguments do not mutate either side; a scheduler fault requires reset or restore.
CIPHERNES_API uint64_t ciphernes_vs_dual_run_frame(CIPHERNES_VsDualHandle* h,const CIPHERNES_VsDualInput* primary,const CIPHERNES_VsDualInput* secondary);
CIPHERNES_API int ciphernes_vs_dual_reset(CIPHERNES_VsDualHandle* h,int hard);
CIPHERNES_API int ciphernes_vs_dual_set_audio_rate(CIPHERNES_VsDualHandle* h,double rate);
CIPHERNES_API const uint32_t* ciphernes_vs_dual_framebuffer(CIPHERNES_VsDualHandle* h,unsigned side); // 256*240 pixels per side
CIPHERNES_API int ciphernes_vs_dual_take_audio(CIPHERNES_VsDualHandle* h,unsigned side,int16_t* out,int cap);
CIPHERNES_API uint64_t ciphernes_vs_dual_watchdog_resets(CIPHERNES_VsDualHandle* h);
// Cabinet output latch level (0/1), or -1 for an invalid session/side.
CIPHERNES_API int ciphernes_vs_dual_coin_line(CIPHERNES_VsDualHandle* h,unsigned side);
// VDS1 only, at a completed paired frame boundary; not interchangeable with NES states.
// Restore stages both sides and preserves the current pair on failure. Drain audio before capture;
// exact audio replay requires the same host rate. Host DIP/coin/service inputs are reapplied.
CIPHERNES_API uint32_t ciphernes_vs_dual_state_size(CIPHERNES_VsDualHandle* h);
CIPHERNES_API uint32_t ciphernes_vs_dual_save_state(CIPHERNES_VsDualHandle* h,uint8_t* out,uint32_t cap);
CIPHERNES_API int ciphernes_vs_dual_load_state(CIPHERNES_VsDualHandle* h,const uint8_t* in,uint32_t size);
// Shared motherboard persistence, exactly 2048 bytes; host owns persistence policy.
CIPHERNES_API uint32_t ciphernes_vs_dual_export_ram(CIPHERNES_VsDualHandle* h,uint8_t* out,uint32_t cap);
CIPHERNES_API int ciphernes_vs_dual_import_ram(CIPHERNES_VsDualHandle* h,const uint8_t* in,uint32_t size);
