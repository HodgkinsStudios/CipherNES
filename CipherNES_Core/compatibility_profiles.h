#pragma once
#include <cstddef>
#include <cstdint>
#include "image_identity.h"

// Opt-in inaccuracies only. Numeric IDs are stable and namespace saved states.
// ROM contents are never patched. Match the original complete input, not a filename.
namespace ciphernes_compat {
enum Id : uint8_t { None = 0, StarsSE = 1, FollyPhase1 = 2, FollyPhase2 = 3, MatrixzChess = 4, JumpyDemo = 5, TopSecretZh = 6, TopSecretZhAlt = 7, BioSenshiM34 = 8, SuborEducationM15 = 9, Fighters97Colour = 10, Fighters97Alt = 11, OdysseyM15 = 12, OdysseyAltM15 = 13, GoldMarsM15 = 14, ShenLongConv = 15, ShenLongConvB1 = 16 };
struct Entry { Id id; const char* title; const char* description; size_t bytes; const char* sha; };
inline constexpr Entry entries[] = {
    {StarsSE, "Stars SE", "Inhibit the initial APU frame IRQ.", 40976,
     "8af02af3831f961bfb0606744c76d505c13817002980c8b4f5b31d7c7d96edb0"},
    {FollyPhase1,"B00daw's Folly - Phase 1","Allow line-0 IRQ and 8x8 background bank switches.",1081360,
     "2e9330b75d623666cc69d809f4eb3c5f2a883b1cce61a2b8dd1c8bcc5d6426b0"},
    {FollyPhase2,"B00daw's Folly - Phase 2","Allow line-0 IRQ and 8x8 background bank switches.",1081360,
     "8bce750ce434dd172ac76a7c30aaaec39823d6d661b19166ad2e3571710d2c81"},
    {MatrixzChess,"Matrixz Chess v0.0","Separate scroll/video writes; initialize CHR banks in order.",40976,
     "716f4ed5ffdb48621c06b64c4c5f0bdf6ac3ec2a93282d05f015ab3cebfbbe44"},
    {JumpyDemo,"Jumpy Demo","Use a linear video-write address during rendering.",24592,
     "caefffc990a2786e68943d091065108fe0b5972cfce8700601d56ff90755105b"},
    {TopSecretZh,"Top Secret (Chinese translation)","Fix the upper PRG window to the final 16 KiB file bank.",294928,
     "39d25922328d33e322eb3c606914daee70863ee313270d97acd47d1243393db0"},
    {TopSecretZhAlt,"Top Secret (Chinese translation, alternate)","Fix the upper PRG window to the final 16 KiB file bank.",294928,
     "590b632e14eac39f425771a5055739b5ff8d033074f80d828012cde62d5fe665"},
    {BioSenshiM34,"Bio Senshi Dan (mapper-34 conversion)","Combine BNROM program banking with wide NINA graphics banks.",262672,
     "27bdd982d99250f7ec8f46f66b6912368239cfcae8413e5bcb14b594124c7887"},
    {SuborEducationM15,"Subor III (mapper-15 conversion)","Map 8 KiB of work RAM and allow graphics RAM writes in all modes.",524304,
     "cbf799de012ea596bd0e7955151fe28dd3b19ca5da70fbe3f36828aab14f4202"},
    {Fighters97Colour,"Colour 2001 Streetfighter II (KOF 97)","Inhibit the initial APU frame IRQ; the game handles cartridge IRQs only.",393232,
     "0592e242609df48f025af9e591c015cac0f77a9f12be6ff1e05e7d86a44aa2c2"},
    {Fighters97Alt,"King of Fighters 99 (KOF 97 conversion)","Inhibit the initial APU frame IRQ; the game handles cartridge IRQs only.",393232,
     "83f4720296265365e7d8229b25a321119f96028fed0c28d194f90bd2130fd884"},
    {OdysseyM15,"A Chinese Odyssey (mapper-15 conversion)","Add work RAM; keep graphics RAM writable.",524304,
     "5b53b17ac042319597bad53dcc09021336cab807f3e28c593967c7504288e76b"},
    {OdysseyAltM15,"A Chinese Odyssey (alternate conversion)","Add work RAM; keep graphics RAM writable.",524304,
     "19e0d37ad013d8bc7942970497a30338c82929a50140367a75b34d6afbcf489a"},
    {GoldMarsM15,"Pocket Monsters Gold (Mars conversion)","Keep graphics RAM writable in every bank mode.",1048592,
     "3293a57ee11089c8e3acf82cee6e184fa977385a65f6e437984b85e46b8e033e"},
    {ShenLongConv,"Dragon Ball: Shen Long no Nazo (mapper-16 conversion)","Map the supplied RAM helper and its two bank latches.",164368,
     "dfbe3985897881eed2f0fe8fda5125fa8e145af90b34e3b8c368d5c98dbd8109"},
    {ShenLongConvB1,"Dragon Ball: Shen Long no Nazo (alternate conversion)","Map the supplied RAM helper and its two bank latches.",268216,
     "4521db550afe394a4fd1fb10fd5b15b9cac6e864952a243f79464c18723ca745"}
};
inline bool usesShenLongConversion(uint8_t id) { return id==ShenLongConv || id==ShenLongConvB1; }
inline bool usesBoard15(uint8_t id) { return id==SuborEducationM15 || id==OdysseyM15 || id==OdysseyAltM15 || id==GoldMarsM15; }
inline bool isFighters97(uint8_t id) { return id==Fighters97Colour || id==Fighters97Alt; }
inline bool usesLogicalLast(uint8_t id) { return id==TopSecretZh || id==TopSecretZhAlt; }
inline bool usesLegacyWriter(uint8_t id) { return id==MatrixzChess || id==JumpyDemo; }
inline Id identify(const uint8_t* p, size_t n) {
    if (!p) return None;
    std::string digest;
    for (const auto& e : entries) {
        if (e.bytes != n) continue;
        if (digest.empty()) digest = ciphernes_image::sha256(p,n);
        if (digest == e.sha) return e.id;
    }
    return None;
}
}
