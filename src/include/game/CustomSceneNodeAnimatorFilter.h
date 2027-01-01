#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"

// size 0x10
struct CustomSceneNodeAnimatorFilter : IComponentBase {
    BODY_INLINE virtual ~CustomSceneNodeAnimatorFilter() // slot +0x00 0x84e44
    {
        if (m_unk_8 != 0)
        {
            delete[] m_unk_8;
            m_unk_8 = 0;
        }
    }

    HEADER_INLINE int CompileFilter(const std::vector<CContainerFilterNode> &, glitch::collada::ISceneNodeAnimator *); // 0x84cc4

    bool m_unk_4; // +0x4
    int *m_unk_8; // +0x8
    int m_unk_C; // +0xC
};
SIZE_IS(CustomSceneNodeAnimatorFilter, 0x10);
AT(CustomSceneNodeAnimatorFilter, m_unk_4, 0x4);
AT(CustomSceneNodeAnimatorFilter, m_unk_8, 0x8);
AT(CustomSceneNodeAnimatorFilter, m_unk_C, 0xC);
