#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x18
struct CNavPath {
    virtual bool GetNextPoint(glitch::core::vector3df &); // slot +0x00 0x1004e2

    ~CNavPath(); // 0x100530
    CNavPath(); // 0x100548
    void ClearPath(); // 0x1004b4
    void AddPoint(const glitch::core::vector3df &); // 0x1004d0
    float GetZonesPath(CZone *, const glitch::core::vector3df &, CZone *, const glitch::core::vector3df &, std::vector<CZonePortal *> &, std::vector<CZonePortal *> &); // 0x100572
    float GetZonesPath(CZone *, const glitch::core::vector3df &, CZone *, const glitch::core::vector3df &, std::vector<CZonePortal *> &); // 0x100796
    bool Set(CZone *, const glitch::core::vector3df &, CZone *, const glitch::core::vector3df &, bool); // 0x100812

    std::vector<glitch::core::vector3df> m_unk_4; // +0x4
    int m_unk_10; // +0x10
    int m_unk_14; // +0x14
};
SIZE_IS(CNavPath, 0x18);
AT(CNavPath, m_unk_4, 0x4);
AT(CNavPath, m_unk_14, 0x14);
