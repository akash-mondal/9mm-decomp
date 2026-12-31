#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/res/onDemandPointer.h"

namespace glitch { namespace collada {
// size 0x20
struct CAnimationBlock {
    ~CAnimationBlock(); // 0x3c50e6
    CAnimationBlock(const glitch::collada::CColladaDatabase &, const glitch::collada::SAnimationClip *, int); // 0x3c540e
    void grab() // the second use loads the block that follows
    {
        ++m_unk_0;
        if (m_unk_0 == 2 && !m_unk_18)
            prepareNextBlock();
    }
    HEADER_INLINE glitch::collada::CAnimationBlock *getBlock(const glitch::collada::SAnimationBlockSearchKey &);
    void free(); // 0x3c5160
    void drop(); // 0x3c519a
    void prepareNextBlock(); // 0x3c55fc

    int m_unk_0; // +0x0
    glitch::collada::CColladaDatabase m_colladaDatabase; // +0x4
    const glitch::collada::SAnimationClip *m_animationClip; // +0xC
    glitch::collada::SAnimationSegment *m_animationSegment; // +0x10
    glitch::res::onDemandPointer<glitch::collada::SAnimationData> m_unk_14; // +0x14
    glitch::collada::CAnimationBlock *m_unk_18; // +0x18
    glitch::collada::CAnimationBlock *m_unk_1C; // +0x1C
};
inline void intrusive_ptr_add_ref(CAnimationBlock *block) { block->grab(); }
}}
SIZE_IS(glitch::collada::CAnimationBlock, 0x20);
AT(glitch::collada::CAnimationBlock, m_unk_0, 0x0);
AT(glitch::collada::CAnimationBlock, m_animationSegment, 0x10);
AT(glitch::collada::CAnimationBlock, m_unk_1C, 0x1C);
