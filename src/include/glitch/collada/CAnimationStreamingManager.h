#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/onDemandPointer.h"

namespace glitch { namespace collada {
// size 0x20
struct CAnimationStreamingManager {
    struct SegmentCacheEntry;
    // size about 0xC (never allocated alone)
    struct SegmentCacheEntry {

        int m_unk_0; // +0x0
        glitch::res::onDemandPointer<glitch::collada::SAnimationData> m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    HEADER_INLINE ~CAnimationStreamingManager(); // 0x31bf76
    CAnimationStreamingManager(); // 0x3c50a2
    void unregisterAnimationBlock(glitch::collada::CAnimationBlock *); // 0x3c51d0
    void release(glitch::collada::CColladaDatabase *); // 0x3c521c
    void checkMemoryUsage(); // 0x3c5276
    void cache(glitch::collada::CAnimationBlock *); // 0x3c52d6
    void registerAnimationBlock(glitch::collada::CAnimationBlock *); // 0x3c539c
    glitch::collada::CAnimationBlock *getAnimationBlock(glitch::collada::SAnimationBlockSearchKey &); // 0x3c5544
    void getAnimationBlock(glitch::collada::SAnimationBlockSearchKey &, boost::intrusive_ptr<glitch::collada::CAnimationBlock> &); // 0x3c5690

    static glitch::collada::CAnimationStreamingManager *Instance[2]; // 0x51d2cc

    __gnu_cxx::__normal_iterator<glitch::collada::CAnimationBlock **, std::vector<glitch::collada::CAnimationBlock *, glitch::core::SAllocator<glitch::collada::CAnimationBlock *> > > m_unk_0; // +0x0
    __gnu_cxx::__normal_iterator<glitch::collada::CAnimationBlock **, std::vector<glitch::collada::CAnimationBlock *, glitch::core::SAllocator<glitch::collada::CAnimationBlock *> > > m_unk_4; // +0x4
    int m_unk_8; // +0x8
    std::vector<glitch::collada::CAnimationStreamingManager::SegmentCacheEntry, glitch::core::SAllocator<glitch::collada::CAnimationStreamingManager::SegmentCacheEntry> > m_unk_C; // +0xC
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::collada::CAnimationStreamingManager, 0x20);
AT(glitch::collada::CAnimationStreamingManager, m_unk_0, 0x0);
AT(glitch::collada::CAnimationStreamingManager, m_unk_C, 0xC);
AT(glitch::collada::CAnimationStreamingManager, m_unk_1C, 0x1C);
SIZE_IS(glitch::collada::CAnimationStreamingManager::SegmentCacheEntry, 0xC); // estimated
AT(glitch::collada::CAnimationStreamingManager::SegmentCacheEntry, m_unk_0, 0x0);
AT(glitch::collada::CAnimationStreamingManager::SegmentCacheEntry, m_unk_8, 0x8);
