#pragma once
#include "std.h"
#include "game/IComponentEventListener.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x34 (never allocated alone)
struct CComponentListenerArray {
    HEADER_INLINE CComponentListenerArray() throw(); // 0x84f9a
    HEADER_INLINE void AddComponent(IComponentEventListener *); // 0x6c3e4
    HEADER_INLINE void RemoveComponent(IComponentEventListener *); // 0x8a960

    ~CComponentListenerArray() {}
    FORCE_INLINE void Notify(int event, const void *data)
    {
        for (int i = 0; i < m_unk_30; ++i)
            pad_0[i]->OnEvent(event, data);
    }

    IComponentEventListener *pad_0[8]; // +0x0
    std::bitset<128ul> m_unk_20; // +0x20
    int m_unk_30; // +0x30
};
SIZE_IS(CComponentListenerArray, 0x34); // estimated
AT(CComponentListenerArray, m_unk_20, 0x20);
AT(CComponentListenerArray, m_unk_30, 0x30);
