#pragma once

#include <string>
#include <vector>

struct ZipRomLoadResult {
    std::vector<unsigned char> romData;
    std::string entryName;
    std::string notice;
};

// Loads one valid iNES/NES 2.0 ROM from a ZIP archive. The loader parses the
// central directory, supports stored and DEFLATE entries, rejects encrypted or
// ZIP64 archives, validates CRC-32, and never writes archive paths to disk.
// Loads the first valid NES/FDS/QD/NSF image from a ZIP archive.
bool loadNesRomFromZip(const std::string& archivePath, ZipRomLoadResult& result, std::string& errorText, bool nsfOnly=false, bool gameOnly=false);

struct Bk2ZipContents {
    std::string header, input, sync;
};
bool loadBk2Zip(const std::string& path, Bk2ZipContents& result, std::string& error);

// Game Boy archives have their own bounded, CRC-validated selection path.
// Member identity is exact decoded SHA-256, never an extracted filesystem path.
struct ZipGbMember { std::string name,hash; uint32_t bytes=0; };
bool listGbRomMembers(const std::string& path,std::vector<ZipGbMember>& members,std::string& error);
bool loadGbRomMember(const std::string& path,const std::string& hash,ZipRomLoadResult& result,std::string& error);
