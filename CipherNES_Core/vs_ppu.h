#pragma once
#include <cstdint>
#include <cstddef>
#include <string_view>
#include "image_identity.h"
// NES 2.0 byte 13 model codes; 0xff means no established RGB model.
// Hardware DAC ROM values (R,G,B each 0..7): NESdev PPU palettes.
namespace vs_ppu {
constexpr uint8_t Unknown = 0xff;
constexpr bool valid(uint8_t m) { return m == 0 || (m >= 2 && m <= 5) || (m >= 8 && m <= 11); }
constexpr bool swapped(uint8_t m) { return m >= 8 && m <= 11; }
constexpr uint8_t statusMask(uint8_t m) { return m == 9 ? 0x3f : (m == 10 || m == 11 ? 0x1f : 0); }
constexpr uint8_t statusValue(uint8_t m) { return m == 9 ? 0x3d : m == 10 ? 0x1c : m == 11 ? 0x1b : 0; }
constexpr uint16_t dac[5][64] = {
 {333,14,6,326,403,503,510,420,320,120,31,40,22,0,0,0,
  555,36,27,407,507,704,700,630,430,140,40,53,44,0,0,0,
  777,357,447,637,707,737,740,750,660,360,70,276,77,0,0,0,
  777,567,657,757,747,755,764,772,773,572,473,276,467,0,0,0},
 {755,637,700,447,44,120,222,704,777,333,750,503,403,660,320,777,
  357,653,310,360,467,657,764,27,760,276,0,200,666,444,707,14,
  3,567,757,70,77,22,53,507,0,420,747,510,407,6,740,0,
  0,140,555,31,572,326,770,630,20,36,40,111,773,737,430,473},
 {0,750,430,572,473,737,44,567,700,407,773,747,777,637,467,40,
  20,357,510,666,53,360,200,447,222,707,3,276,657,320,0,326,
  403,764,740,757,36,310,555,6,507,760,333,120,27,0,660,777,
  653,111,70,630,22,14,704,140,0,77,420,770,755,503,31,444},
 {507,737,473,555,40,777,567,120,14,0,764,320,704,666,653,467,
  447,44,503,27,140,430,630,53,333,326,0,6,700,510,747,755,
  637,20,3,770,111,750,740,777,360,403,357,707,36,444,0,310,
  77,200,572,757,420,70,660,222,31,0,657,773,407,276,760,22},
 {430,326,44,660,0,755,14,630,555,310,70,3,764,770,40,572,
  737,200,27,747,0,222,510,740,653,53,447,140,403,0,473,357,
  503,31,420,6,407,507,333,704,22,666,36,20,111,773,444,707,
  757,777,320,700,760,276,777,467,0,750,637,567,360,657,77,120}
};
constexpr uint32_t color(uint8_t model, uint8_t index, uint8_t emphasis) {
    const uint16_t d = dac[model >= 2 && model <= 5 ? model - 1 : 0][index & 63];
    const uint32_t r = (emphasis & 1) ? 255 : (d / 100) * 255 / 7;
    const uint32_t g = (emphasis & 2) ? 255 : (d / 10 % 10) * 255 / 7;
    const uint32_t b = (emphasis & 4) ? 255 : (d % 10) * 255 / 7;
    return 0xff000000u | (r << 16) | (g << 8) | b;
}
// Exact legacy stored-image identities, restricted to 48 KiB VS mapper-99
// images. This supplies missing board metadata only, never changes ROM bytes.
// VS SMB uses RP2C04-0004 per NESdev and cabinet chipset documentation.
constexpr uint8_t legacyModel(std::size_t bytes, uint32_t crc) {
    if (bytes != 49168) return Unknown;
    switch (crc) {
        case 0x354be14c: case 0xd1572992: case 0x024779e5: return 5;
        // NES 2.0 reference identifies Ninja Jajamaru-kun as RC2C05-01.
        case 0xeb1edf13: return 8;
        default: return Unknown;
    }
}
// The Vs. System MMC1 daughterboard has RP2C04-0003. Compare exact
// original wrapper/size/SHA-256: stock MAME-matched chips and the archived
// same-PRG derivative. Never replace derivative CHR pixels or enable VS on
// home MMC1 games without verified cabinet metadata.
inline bool legacyVsMmc1(const uint8_t* image, std::size_t bytes) {
    if (!image || bytes != 98320u) return false;
    constexpr uint8_t header[16]={0x4e,0x45,0x53,0x1a,4,4,0x10,0x01,0,0,0,0,0,0,0,0};
    for (unsigned i=0;i<16;++i) if (image[i]!=header[i]) return false;
    const auto sha=ciphernes_image::sha256(image,bytes);
    return sha=="7c981cbb4bbec28007f81b4f776895dc274e248f2b78b2910ad5b424e31f4fef" ||
           sha=="bf9aa7c54ad2e69f95875576c3d844672e2db233492890c5667ffbe7bdd649cc";
}
// Exact CP043 derivatives of the verified RP2C04-0004 VS SMB board.
// A missing CHR socket is not repaired: only the PPU metadata is supplied.
constexpr uint8_t legacyDerivativeDigest(std::size_t bytes, std::string_view sha) {
    if (bytes == 49168u && sha == "e89d2a745beab1979e89ff0e47b38530c17cb4810efd6858850661d2280ddcc2") return 5;
    if (bytes == 40976u && sha == "b020f7f8c31d8292bb9b5279f53ccbe8b0f4a80709128326b3f91f62f74387cb") return 5;
    return Unknown;
}
inline uint8_t legacyDerivativeModel(const uint8_t* image, std::size_t bytes) {
    if (!image || (bytes != 49168u && bytes != 40976u)) return Unknown;
    const uint8_t header[16]={0x4e,0x45,0x53,0x1a,2,uint8_t(bytes==49168u?2:1),0x31,0x61,0,0,0,0,0,0,0,0};
    for (unsigned i=0;i<16;++i) if (image[i]!=header[i]) return Unknown;
    return legacyDerivativeDigest(bytes,ciphernes_image::sha256(image,bytes));
}
// CP143: exact legacy VS SMB overdump and VS Blink derivatives with a missing
// VS console flag. The SMB payload matches the verified original byte-for-byte;
// the two Blink variants have identical declared PRG/CHR and verified arcade
// credit and controller-driven gameplay. The 64-byte tails are not cartridge sockets.
constexpr uint8_t legacyMissingVsDigest(std::size_t bytes, std::string_view sha) {
    if (bytes == 49232u && (sha == "ded9969c877df04c86937a16ac2e959cd3d72bfec05b94f33463442377be6b5a" ||
                            sha == "d4afc81627d5046cccf0b69c518cd0d6097b25990be6d7291574380795635067")) return 5;
    if (bytes == 49168u && sha == "4f873bc6a4f398b29807031a399bb9b43e8562d3b1259180c204fc732987a5a3") return 5;
    return Unknown;
}
inline uint8_t legacyMissingVsModel(const uint8_t* image, std::size_t bytes) {
    if (!image || (bytes != 49232u && bytes != 49168u)) return Unknown;
    constexpr uint8_t header[16]={0x4e,0x45,0x53,0x1a,2,2,0x31,0x60,0,0,0,0,0,0,0,0};
    for (unsigned i=0;i<16;++i) if (image[i]!=header[i]) return Unknown;
    return legacyMissingVsDigest(bytes,ciphernes_image::sha256(image,bytes));
}

}
