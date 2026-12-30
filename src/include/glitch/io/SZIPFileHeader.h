#pragma once
#include "std.h"
#include "fwd.h"

namespace glitch { namespace io {
#pragma pack(push, 1)
struct SZIPFileDataDescriptor {
    unsigned int CRC32; // +0x0
    unsigned int CompressedSize; // +0x4
    unsigned int UncompressedSize; // +0x8
};

// a file in a zip archive (Irrlicht 1.5)
struct SZIPFileHeader {
    unsigned int Sig; // +0x0
    short VersionToExtract; // +0x4
    short GeneralBitFlag; // +0x6
    short CompressionMethod; // +0x8
    short LastModFileTime; // +0xA
    short LastModFileDate; // +0xC
    SZIPFileDataDescriptor DataDescriptor; // +0xE
    short FilenameLength; // +0x1A
    short ExtraFieldLength; // +0x1C
};
#pragma pack(pop)
}}
SIZE_IS(glitch::io::SZIPFileHeader, 0x1E);
