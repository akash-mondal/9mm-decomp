#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x2C
struct CFollowWaypointComponent : IComponent {
    virtual ~CFollowWaypointComponent(); // slot +0x00 0x9c3c4
    virtual int GetType() const; // slot +0x0C 0x9c190
    virtual void Load(CMemoryStream *); // slot +0x10 0x9c3f4
    virtual void Init(); // slot +0x14 0x9c30e
    virtual void Update(int); // slot +0x20 0x9c262

    CFollowWaypointComponent(CGameObject *); // 0x9c444
    void SetNextPoint(CWayPointObject *); // 0x9c19a

    CComponentFollowWaypoint *m_componentFollowWaypoint; // +0x10
    CWayPointObject *m_unk_14; // +0x14
    CWayPointObject *m_unk_18; // +0x18
    glitch::core::vector3df m_unk_1C; // +0x1C, direction to the next point
    float m_unk_28; // +0x28
};
SIZE_IS(CFollowWaypointComponent, 0x2C);
AT(CFollowWaypointComponent, m_componentFollowWaypoint, 0x10);
AT(CFollowWaypointComponent, m_unk_1C, 0x1C);
AT(CFollowWaypointComponent, m_unk_28, 0x28);
