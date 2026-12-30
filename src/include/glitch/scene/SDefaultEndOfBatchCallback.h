#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace scene {
// size about 0x2C (never allocated alone)
struct SDefaultEndOfBatchCallback {
    HEADER_INLINE virtual ~SDefaultEndOfBatchCallback(); // slot +0x00 0x355000
    HEADER_INLINE virtual void operator()(const glitch::scene::CAppendMeshBuffer &, const boost::intrusive_ptr<glitch::video::CMaterial> &); // slot +0x08 0x355518

    HEADER_INLINE void finalize(); // 0x3558ca

    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    int m_unk_C; // +0xC
    int m_unk_10; // +0x10
    std::map<unsigned int, glitch::scene::SBatchConfig> m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::scene::SDefaultEndOfBatchCallback, 0x2C); // estimated
AT(glitch::scene::SDefaultEndOfBatchCallback, m_unk_4, 0x4);
AT(glitch::scene::SDefaultEndOfBatchCallback, m_unk_C, 0xC);
AT(glitch::scene::SDefaultEndOfBatchCallback, m_unk_14, 0x14);
