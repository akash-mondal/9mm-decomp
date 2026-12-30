#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentWaypoint.h"

// size 0x3C
struct CWayPointObject : CComponentWaypoint {
    virtual ~CWayPointObject(); // slot +0x00 0xfebac
    virtual void Update(int); // slot +0x08 0xfeac4
    virtual void Init(CZone *); // slot +0x0C 0xfeaca

    CWayPointObject(CZone *); // 0xfebba
    void Create(CMemoryStream *); // 0xfeb8c

    CWayPointObject *m_wayPointObject; // +0x2C
    CZone *m_zone; // +0x30
    bool m_unk_34; // +0x34
    int m_unk_38; // +0x38
};
SIZE_IS(CWayPointObject, 0x3C);
AT(CWayPointObject, m_wayPointObject, 0x2C);
AT(CWayPointObject, m_unk_38, 0x38);
