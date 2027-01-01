#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponentBase.h"
#include "game/CContainerFlare.h"

// size 0x20
struct CComponentLensFlare : IComponentBase {
    HEADER_INLINE virtual ~CComponentLensFlare() HEADER_EMPTY_BODY // slot +0x00 0x204f0

    HEADER_INLINE void Load(CMemoryStream *stream) // 0x20b18
        HEADER_BODY({
            m_unk_4 = stream->ReadFloat();
            m_unk_8 = stream->ReadFloat();
            m_unk_C = stream->ReadFloat();
            m_unk_10 = stream->ReadFloat();

            const int flareCount = stream->ReadInt();
            m_unk_14.clear();
            for (int i = 0; i < flareCount; ++i) {
                {
                    CContainerFlare flare;
                    m_unk_14.push_back(flare);
                }
                m_unk_14.back().Load(stream);
            }
        })

    float m_unk_4; // +0x4
    float m_unk_8; // +0x8
    float m_unk_C; // +0xC
    float m_unk_10; // +0x10
    std::vector<CContainerFlare> m_unk_14; // +0x14
};
SIZE_IS(CComponentLensFlare, 0x20);
AT(CComponentLensFlare, m_unk_4, 0x4);
AT(CComponentLensFlare, m_unk_C, 0xC);
AT(CComponentLensFlare, m_unk_14, 0x14);
