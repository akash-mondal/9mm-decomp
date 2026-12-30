#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace io {
#pragma pack(push, 1)
// a file in the central directory of a zip archive (Irrlicht 1.5)
struct SZIPCDFileHeader {
    unsigned int Sig; // +0x0
    unsigned short VersionMadeBy; // +0x4
    unsigned short VersionToExtract; // +0x6
    unsigned short GeneralBitFlag; // +0x8
    unsigned short CompressionMethod; // +0xA
    unsigned short LastModFileTime; // +0xC
    unsigned short LastModFileDate; // +0xE
    unsigned int CRC32; // +0x10
    unsigned int CompressedSize; // +0x14
    unsigned int UncompressedSize; // +0x18
    unsigned short FilenameLength; // +0x1C
    unsigned short ExtraFieldLength; // +0x1E
    unsigned short FileCommentLength; // +0x20
    unsigned short DiskNumberStart; // +0x22
    unsigned short InternalFileAttributes; // +0x24
    unsigned int ExternalFileAttributes; // +0x26
    unsigned int RelativeOffsetOfLocalHeader; // +0x2A
};
#pragma pack(pop)
}}
SIZE_IS(glitch::io::SZIPCDFileHeader, 0x2E);
