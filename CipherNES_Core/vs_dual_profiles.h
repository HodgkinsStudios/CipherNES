#pragma once
#include <string_view>
#include <cstdint>
#include <cstddef>
#include <algorithm>
#include <array>
#include <vector>

// Exact stored-image identities. Unless noted, all populated 8 KiB PRG/CHR sockets of
// each pair match the published arcade chip SHA-1 reference. Roles follow
// the 1x (primary) and 6x (secondary) socket groups, not the filename.
// Source: https://github.com/mamedev/mame/blob/master/src/mame/nintendo/vsnes.cpp
// These profiles are used ONLY by the explicit paired loader.
namespace vs_dual_profiles {
enum class PrimaryLayout : uint8_t { Native, RepeatedSparseSockets, ReversedChr, TrailingEmptyPrg };
struct Pair {
    const char* set;
    const char* primary;
    const char* secondary;
    uint8_t ppu;
    std::size_t bytes=49168u;
    bool emptyFirstPrg=false;
    PrimaryLayout layout=PrimaryLayout::Native;
    constexpr std::size_t sideBytes(bool isPrimary) const {
        return isPrimary && layout==PrimaryLayout::RepeatedSparseSockets ? 49168u : bytes;
    }
    constexpr bool contains(std::string_view sha, std::size_t size) const {
        return (sha==primary && size==sideBytes(true)) || (sha==secondary && size==sideBytes(false));
    }
};
inline constexpr Pair pairs[] = {
 {"balonfgt", "0974145042174e4bcc4aab67cbbb5c8f95ca6c0008b55f185e498dd9568241b7", "8f79a0d0b3b9ca1837015421a049696bfe3ea156cc861de91066c488cf02f576", 4},
 {"vsbballjb", "b34cfee893d16c1684ccf858786662c9ad415cb55645a802204bc4f5eedc308e", "944a0272a3e6cd0eb471d0f0b077fc9a308be0fccd5673b3c6fbcd49b5a86ddf", 2},
 {"vsbballja", "96e79e759b8a72edf71249dfebe7c998714d3d3c8465f20301e25b7519283b4d", "edfef341c6d4346071ff854c3ba8af90d6bf04eb4a138442006c5290f01ed419", 2},
 // US Vs. Baseball: every socket identified. The secondary archive retains its own
 // two one-bit CHR differences; never borrow or substitute graphics from its peer.
 {"vsbball", "6bd8c3a88a2115ccb38a2b855ea5b41d45076f5163cba0a3b3672923eab67320", "6c822468796ca47a2a3f283c29745a35d5ff828374c7497e149eb977ca62d1ec", 2},
 // Vs. Ice Climber Dual: the primary archive contains a duplicate PRG socket
 // in its second CHR slot. Keep both originals untouched on explicit pairing.
 {"iceclmrd", "b0281b9df1ffd29d3c8d8548d722857bbfb4b578d6350f83774a77a79bc87612", "d4b5ab9ec5189329ebb412fa9359108a189d6f6600bf4a739eb43df42bfe2c3e", 5},
 // MAME vstennisa: complete six-socket sets per side, RC2C03B.
 {"vstennisa", "00ec471ceefda2281b4a76d4f6a976cec9767affde8fd9b4c52422e4bb4901e8", "b94000f717a591ed8ae78c0829f12c7b18f794dcc2fd0977be6fe4587ee5c6f4", 0},
 {"wrecking", "e96049b3ffda0a3d72006780a7dbf17c416824713be93b45b251972399719099", "30dc9f96de04f314126248a1d6e6c9f87916591c3f3439922040821359078fa7", 3},
 // Exact archival primary: both physical 8 KiB CHR sockets are present
 // but stored in reverse order. Canonical pair remains preferred.
 {"wrecking", "99ff5a1151f8c35e3cf007f8afbc1504e47388fd6aaebbe1270cd004a50dc9b6",
  "30dc9f96de04f314126248a1d6e6c9f87916591c3f3439922040821359078fa7", 3, 49168u, false, PrimaryLayout::ReversedChr},
 {"vsmahjng", "3d6d571f9997fe75029a5424b6d95222c7de9a6ffb3c77fe33124b28c9ba9f03", "e7da5a83c3cd5b7628e359bbf419ee9cd869e7ba0371af32c2f721d03fd100fb", 0, 40976u, true},
 // Mahjong primary archive: the vacant first CPU socket is stored as an all-zero fourth bank.
 {"vsmahjng", "a5105974b081bf0e75d5a5d181b0c520cb72c2ce1bb5e7ac77f10934d02ed39d", "e7da5a83c3cd5b7628e359bbf419ee9cd869e7ba0371af32c2f721d03fd100fb", 0, 40976u, true, PrimaryLayout::TrailingEmptyPrg},
 // Alternate archive: same three populated PRG sockets and one CHR socket.
 // The image repeats the last PRG socket and the sole CHR socket as padding.
 {"vsmahjng", "4c61d81ef5cf4c95707d5e4987b470e3bbe41799b26638942b0aa9a5e3ee2e19", "e7da5a83c3cd5b7628e359bbf419ee9cd869e7ba0371af32c2f721d03fd100fb", 0, 40976u, true, PrimaryLayout::RepeatedSparseSockets},
};
inline const Pair* find(std::string_view sha, std::size_t bytes) {
 for (const auto& p:pairs) if (p.contains(sha,bytes)) return &p;
 return nullptr;
}
// Select a byte-exact physical view after whole-image pair/profile verification.
// $8000-$9FFF is an unpopulated socket, modeled by the mapper's open-bus mask.
enum class SparseArchiveHeader : uint8_t { PairedLegacy, StandaloneVsLegacy };
inline bool repeatedSparseSocketView(const std::vector<uint8_t>& in,std::vector<uint8_t>& out,
                                     SparseArchiveHeader kind) {
    constexpr std::size_t slot=8192u,hdr=16u;
    constexpr std::array<uint8_t,hdr> pairedHeader{{'N','E','S',0x1a,2,2}};
    constexpr std::array<uint8_t,hdr> standaloneHeader{{'N','E','S',0x1a,2,2,0x30,0x61}};
    const auto& header=kind==SparseArchiveHeader::StandaloneVsLegacy ? standaloneHeader : pairedHeader;
    if(in.size()!=hdr+6*slot || !std::equal(header.begin(),header.end(),in.begin()))return false;
    auto i=in.begin()+hdr;
    if(!std::equal(i+2*slot,i+3*slot,i+3*slot) || !std::equal(i+4*slot,i+5*slot,i+5*slot))return false;
    auto next=std::vector<uint8_t>(hdr+5*slot,0);
    std::copy_n(in.begin(),hdr,next.begin());next[5]=1;
    std::copy_n(i,3*slot,next.begin()+hdr+slot);
    std::copy_n(i+4*slot,slot,next.begin()+hdr+4*slot);
    out.swap(next);return true;
}
// Called only after exact identity/partner verification. Keep the unpopulated
// CPU socket open-bus and retain only the original, physically present banks.
inline bool trailingEmptyPrgView(const std::vector<uint8_t>& in,std::vector<uint8_t>& out) {
    constexpr std::size_t h=16u, b=8192u;
    constexpr std::array<uint8_t,h> head{{'N','E','S',0x1a,2,1,0x30,0x61}};
    if (in.size()!=h+5u*b || !std::equal(head.begin(),head.end(),in.begin()) ||
        !std::all_of(in.begin()+h+3u*b,in.begin()+h+4u*b,[](uint8_t x){return x==0;})) return false;
    auto view=in;
    std::rotate(view.begin()+h,view.begin()+h+3u*b,view.begin()+h+4u*b);
    out.swap(view);return true;
}
inline const Pair* match(std::string_view primary,std::string_view secondary) {
 for (const auto& p:pairs) if (primary==p.primary && secondary==p.secondary) return &p;
 return nullptr;
}
}
