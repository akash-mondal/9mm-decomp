#pragma once
#include "std.h"
#include "fwd.h"
#include "game/SourceRoot.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/vector3d.h"

// __FILE__ of the header: the files of its own directory include it with the full path
#ifndef ZONES_MANAGER_FILE
#define ZONES_MANAGER_FILE SOURCE_ROOT "../../src/Gameplay/Core/Zones/ZonesManager.h"
#endif

// size 0x54
struct CZonesManager {
    ~CZonesManager(); // 0x1128c6
    CZonesManager(); // 0x1129d0
    void Reset(); // 0x11274c
    CZone *GetZoneFromPos(const glitch::core::vector3df &); // 0x11276a
    CZonePortal *FindPortal(int); // 0x1127e0
    CZone *GetZoneFromIndex(int); // 0x112806
    void AddOcclusion(int, int); // 0x112818
    void AddPortal(CZonePortal *); // 0x112842
    void AddZone(CZone *); // 0x112860
    void SetCamPath(const std::vector<glitch::core::vector3df> &, CZone *); // 0x11289a
    void UpdateVisibility(const glitch::scene::SViewFrustum *); // 0x112af4
    void TeleportInZone(CZone *); // 0x112bc2
    CWayPointObject *FindWayPoint(int); // 0x112c16
    CGameObject *FindObject(int); // 0x112c4e
    void UpdateNavMeshVisibility(); // 0x112c86
    CZone *FindZone(int); // 0x112cb2
    void Draw(); // 0x112cd8
    int FindZoneIndex(int); // 0x112d42
    void Update(float); // 0x112d72
    void SaveLoad(CMemoryStream *); // 0x112e40
    void SaveSave(CMemoryStream *); // 0x112f56
    void AddGlobalObject(CGameObject *); // 0x11304e
    void RemoveGlobalObject(CGameObject *); // 0x11306c
    CZone *FindOrCreateMetaZone(int, int); // 0x1130ae
    void Init(); // 0x1131de

    static CZonesManager *Singleton; // 0x518c48
    static CZonesManager *GetInstance()
    {
        if (!Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 86, ZONES_MANAGER_FILE);
        return Singleton;
    }

    CZone *m_unk_0; // +0x0
    glitch::core::vector3df m_unk_4; // +0x4
    bool m_unk_10; // +0x10
    bool m_unk_11; // +0x11
    std::vector<glitch::core::vector3df> m_unk_14; // +0x14
    CZone *m_unk_20; // +0x20
    std::vector<CZone *> m_unk_24; // +0x24
    std::vector<CZonePortal *> m_unk_30; // +0x30
    std::vector<CGameObject *> m_unk_3C; // +0x3C
    std::vector<std::pair<int, int> > m_unk_48; // +0x48
};
SIZE_IS(CZonesManager, 0x54);
AT(CZonesManager, m_unk_0, 0x0);
AT(CZonesManager, m_unk_20, 0x20);
AT(CZonesManager, m_unk_48, 0x48);
