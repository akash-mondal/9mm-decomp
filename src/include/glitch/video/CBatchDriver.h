#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/SCompileInfo.h"
#include "glitch/video/CNullDriver.h"

namespace glitch { namespace video {
// size 0x23C
struct CBatchDriver : glitch::video::CNullDriver {
    HEADER_INLINE virtual ~CBatchDriver(); // slot +0x00 0x3aafd0
    virtual void draw(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, glitch::video::CDriverBinding **, const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &); // slot +0x38 0x3aac70
    virtual void flush(); // slot +0x1DC 0x3a92fa

    CBatchDriver(unsigned int, unsigned int, glitch::video::IVideoDriver *); // 0x3a935a
    HEADER_INLINE void releaseBuffer(); // 0x354bc4
    HEADER_INLINE void initBuffer(); // 0x354c78
    bool thisAppendBatch(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, const glitch::video::CPrimitiveStream &, const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &); // 0x3a9a02

    unsigned int m_unk_204; // +0x204
    unsigned int m_unk_208; // +0x208
    glitch::scene::IEndOfBatchCallback *m_unk_20C; // +0x20C
    glitch::scene::ISegmentCompileCallback *m_unk_210; // +0x210
    glitch::scene::ISplitSegmentChoiceCallback *m_splitSegmentChoiceCallback; // +0x214
    glitch::scene::SCompileInfo m_compileInfo; // +0x218
    glitch::core::vector3df m_unk_228; // +0x228
    unsigned int m_unk_234; // +0x234
    bool m_unk_238; // +0x238
};
}}
SIZE_IS(glitch::video::CBatchDriver, 0x23C);
AT(glitch::video::CBatchDriver, m_unk_204, 0x204);
AT(glitch::video::CBatchDriver, m_splitSegmentChoiceCallback, 0x214);
AT(glitch::video::CBatchDriver, m_unk_238, 0x238);
