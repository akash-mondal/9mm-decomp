#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x34 (never allocated alone)
struct CComponentListenerArray {
    CComponentListenerArray(); // 0x84f9a
    void AddComponent(IComponentEventListener *); // 0x6c3e4
    void RemoveComponent(IComponentEventListener *); // 0x8a960

    IComponentEventListener *pad_0[8]; // +0x0
    std::bitset<128ul> m_unk_20; // +0x20
    int m_unk_30; // +0x30
};
SIZE_IS(CComponentListenerArray, 0x34); // estimated
AT(CComponentListenerArray, m_unk_20, 0x20);
AT(CComponentListenerArray, m_unk_30, 0x30);
