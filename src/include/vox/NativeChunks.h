#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/NativeFormat.h"

namespace vox {
// size about 0x2C (never allocated alone)
struct NativeChunks {

    NativeChunks() : m_dataOffset(0) {}

    int m_fileId; // +0x0
    int m_headerSize; // +0x4
    char m_header[12]; // +0x8
    int m_dataOffset; // +0x14
    int m_formatId; // +0x18
    int m_formatSize; // +0x1C
    vox::NativeFormat m_format; // +0x20
};
}
SIZE_IS(vox::NativeChunks, 0x2C); // estimated
AT(vox::NativeChunks, m_fileId, 0x0);
AT(vox::NativeChunks, m_formatSize, 0x1C);
