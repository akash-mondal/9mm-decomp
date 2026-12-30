#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// size 0x3C
struct CWayPointObject {
    virtual ~CWayPointObject(); // slot +0x00 0xfebac
    virtual void Update(int); // slot +0x08 0xfeac4
    virtual void Init(CZone *); // slot +0x0C 0xfeaca

    CWayPointObject(CZone *); // 0xfebba
    void Create(CMemoryStream *); // 0xfeb8c

    int m_unk_4; // +0x4
    bool m_unk_8; // +0x8
    glitch::core::vector3df m_unk_C; // +0xC
    int m_unk_18; // +0x18
    bool m_unk_1C; // +0x1C
    char pad_1D[1]; // +0x1D
    bool m_unk_1E; // +0x1E
    bool m_unk_1F; // +0x1F
    char pad_20[12]; // +0x20
    CWayPointObject *m_wayPointObject; // +0x2C
    CZone *m_zone; // +0x30
    bool m_unk_34; // +0x34
    int m_unk_38; // +0x38
};
SIZE_IS(CWayPointObject, 0x3C);
AT(CWayPointObject, m_unk_4, 0x4);
AT(CWayPointObject, m_unk_1E, 0x1E);
AT(CWayPointObject, m_unk_38, 0x38);
