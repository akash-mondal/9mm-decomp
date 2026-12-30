#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISegmentCompileCallback.h"
#include "glitch/scene/SBatchConfig.h"

namespace glitch { namespace scene {
// size about 0x2C (never allocated alone)
struct SDefaultEndOfBatchCallback : glitch::scene::IEndOfBatchCallback {
    SDefaultEndOfBatchCallback(glitch::scene::CBatchSceneNode *batchNode, glitch::scene::SDefaultSegmentCompileCallback *segmentCallback, glitch::video::IVideoDriver *videoDriver, glitch::video::E_BUFFER_USAGE usage)
        : m_unk_4(batchNode), m_unk_8(segmentCallback), m_unk_C(videoDriver), m_unk_10(usage) {}
    HEADER_IMPLICIT(HEADER_INLINE virtual ~SDefaultEndOfBatchCallback();) // slot +0x00 0x355000
    HEADER_INLINE virtual void operator()(const glitch::scene::CAppendMeshBuffer &, const boost::intrusive_ptr<glitch::video::CMaterial> &); // slot +0x08 0x355518

    HEADER_INLINE void finalize(); // 0x3558ca

    glitch::scene::CBatchSceneNode *m_unk_4; // +0x4
    glitch::scene::SDefaultSegmentCompileCallback *m_unk_8; // +0x8
    glitch::video::IVideoDriver *m_unk_C; // +0xC
    glitch::video::E_BUFFER_USAGE m_unk_10; // +0x10
    std::map<unsigned int, glitch::scene::SBatchConfig> m_unk_14; // +0x14
};
}}
SIZE_IS(glitch::scene::SDefaultEndOfBatchCallback, 0x2C); // estimated
AT(glitch::scene::SDefaultEndOfBatchCallback, m_unk_4, 0x4);
AT(glitch::scene::SDefaultEndOfBatchCallback, m_unk_C, 0xC);
AT(glitch::scene::SDefaultEndOfBatchCallback, m_unk_14, 0x14);
