#pragma once
#include "vs_dual_profiles.h"
#include "image_identity.h"
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

// Only exact verified split originals can request paired mode. A partner
// must be present as an actual file with its independent exact identity.
// No name, extension, heuristic pairing or missing-ROM reconstruction.
namespace vs_dual_autodetect {
inline std::string hashAtSize(const std::filesystem::path& path, size_t expected) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(path,ec) || ec ||
        std::filesystem::file_size(path,ec)!=expected || ec) return {};
    std::ifstream in(path,std::ios::binary);
    std::vector<uint8_t> bytes(expected);
    if (!in.read(reinterpret_cast<char*>(bytes.data()),bytes.size()) ||
        in.peek()!=std::char_traits<char>::eof()) return {};
    return ciphernes_image::sha256(bytes.data(),bytes.size());
}
struct Match {const vs_dual_profiles::Pair* pair=nullptr;std::string partnerSha;std::filesystem::path partner;};
inline Match find(const std::filesystem::path& first) {
    std::error_code ec;
    if(!std::filesystem::is_regular_file(first,ec)||ec)return {};
    const auto size=std::filesystem::file_size(first,ec);if(ec)return {};
    bool sizeMatches=false;
    for(const auto& p:vs_dual_profiles::pairs)
        if(p.sideBytes(true)==size || p.sideBytes(false)==size)sizeMatches=true;
    if(!sizeMatches)return {};
    const auto sha=hashAtSize(first,size);
    const auto* pair=vs_dual_profiles::find(sha,size);if(!pair)return {};
    Match result{pair,sha==pair->primary?pair->secondary:pair->primary,{}};
    auto dir=first.parent_path();if(dir.empty())dir=".";
    // Deterministic choice if multiple byte-identical copies are present.
    // A directory error does not allow a guessed or partial match.
    std::vector<std::filesystem::path> candidates;
    for(std::filesystem::directory_iterator it(dir,std::filesystem::directory_options::skip_permission_denied,ec),end;
        !ec&&it!=end;it.increment(ec)) {
        std::error_code fileError;
        if(it->is_regular_file(fileError)&&!fileError)candidates.push_back(it->path());
    }
    if(ec)return result;
    std::sort(candidates.begin(),candidates.end());
    // A verified side can have more than one exact archival counterpart.
    // Preserve canonical profile order when both counterparts are present.
    for(const auto& p:vs_dual_profiles::pairs) {
        if(!p.contains(sha,size))continue;
        const bool firstIsPrimary=sha==p.primary;
        const auto* partnerHash=firstIsPrimary?p.secondary:p.primary;
        for(const auto& path:candidates)
            if(hashAtSize(path,p.sideBytes(!firstIsPrimary))==partnerHash)
                return {&p,partnerHash,path};
    }
    return result;
}
}
