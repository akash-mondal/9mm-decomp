#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/EventManager.h"
#include "game/IEventRecv.h"
#include "glitch/core/aabbox3d.h"

// size 0x11C
struct CZone : EventManager, IEventRecv {
    virtual ~CZone(); // slot +0x00 0x10f884
    virtual void OnReceiverAttached(unsigned int, bool); // slot +0x08 0x10ddfe
    virtual void OnReceiverDetached(unsigned int, bool); // slot +0x0C 0x10f110
    virtual void SaveLoad(CMemoryStream *); // slot +0x10 0x10e8e0
    virtual void SaveSave(CMemoryStream *); // slot +0x14 0x10e770
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x18 0x10ea64

    CZone(); // 0x10fb62
    void SetInvisible(); // 0x10dcc8
    bool IsCollisionActive() const; // 0x10dd56
    void RegisterActive(); // 0x10dd60
    void UnregisterActive(); // 0x10dd6e
    bool IsExterior() const; // 0x10dd7c
    CNavMesh *GetNavMesh() const; // 0x10dd8c
    void DetachObjectEvents(); // 0x10ddac
    void OnBecomeInactive(); // 0x10de72
    void OnBecomeActive(); // 0x10deae
    CZone *CheckChangedZone(const glitch::core::vector3df &, const glitch::core::vector3df &, const CZonePortal *); // 0x10deea
    void AddPortal(CZonePortal *); // 0x10dfca
    void AddSpawnPoint(CSpawnPointObject *); // 0x10e020
    CZone *CheckChangedZone(const glitch::core::vector3df &, const glitch::core::vector3df &, std::vector<CZone *> &, std::vector<glitch::core::vector3df> &, const CZonePortal *); // 0x10e04c
    void Load(); // 0x10e1be
    void CreateMetaZone(CTemplateMetaZone *); // 0x10e2ee
    CWayPointObject *GetWayPoint(int); // 0x10e3ae
    CGameObject *FindObject(int); // 0x10e3da
    CSpawnPointObject *FindFirstSpawnPointEnabled(); // 0x10e400
    CSpawnPointObject *FindSpawnPoint(int); // 0x10e42a
    void Draw(); // 0x10e456
    CZone *CheckChangedZone(const std::vector<glitch::core::vector3df> &); // 0x10e538
    void AddCoverPoints(const std::vector<CCoverPoint *> &); // 0x10e592
    void UpdateNavMeshVisibility(); // 0x10e60e
    void SetBatchVisibility(const std::vector<void *> &, bool); // 0x10e660
    void ForceVisible(); // 0x10e6ec
    void RemoveObject(CGameObject *); // 0x10e87e
    void AddObject(CGameObject *); // 0x10e8c2
    void SetVisible(const glitch::scene::SViewFrustum *, const CZonePortal *, std::vector<std::pair<const CZone *, std::pair<const CZonePortal *, const CZonePortal *> > > &); // 0x10eb2a
    void SetVisible(const glitch::scene::SViewFrustum *); // 0x10eda4
    void DetachAllEventsFromGlobalEventManager(); // 0x10ee1a
    void Unload(bool); // 0x10ee98
    void AddWayPoint(CWayPointObject *); // 0x10f184
    void UpdateAddRemoveLists(); // 0x10f248
    void Update(int); // 0x10f344
    void Reset(); // 0x10f4ba
    void InitZones(); // 0x10f548
    void Init2(); // 0x10f590
    void Init1(); // 0x10f716
    void CreateMetaZone(CMemoryStream *); // 0x10f758
    void Create(CMemoryStream *); // 0x10f7b2

    int m_unk_44; // +0x44
    CZoneSceneNode *m_zoneSceneNode; // +0x48
    glitch::core::stringc m_unk_4C; // +0x4C
    glitch::scene::CBatchSceneNode *m_batchSceneNode; // +0x50
    std::vector<CGameObject *> m_unk_54; // +0x54
    std::vector<CGameObject *> m_unk_60; // +0x60
    std::vector<CGameObject *> m_unk_6C; // +0x6C
    std::list<TCoverObject> m_unk_78; // +0x78
    std::vector<CSpawnPointObject *> m_unk_80; // +0x80
    int m_unk_8C; // +0x8C
    int m_unk_90; // +0x90
    unsigned char m_unk_94; // +0x94
    std::vector<CZonePortal *> m_unk_98; // +0x98
    std::vector<glitch::scene::SViewFrustum> m_unk_A4; // +0xA4
    glitch::core::aabbox3df m_unk_B0; // +0xB0
    int m_unk_C8; // +0xC8
    CNavMesh *m_unk_CC; // +0xCC
    CNavMesh *m_unk_D0; // +0xD0
    bool m_unk_D4; // +0xD4
    std::list<TWayPoint> m_unk_D8; // +0xD8
    std::list<TWayPoint> m_unk_E0; // +0xE0
    std::list<TWayPoint> m_unk_E8; // +0xE8
    std::list<TWayPoint> m_unk_F0; // +0xF0
    std::vector<int> m_unk_F8; // +0xF8
    std::vector<CZone *> m_unk_104; // +0x104
    std::string m_unk_110; // +0x110
    int m_unk_114; // +0x114
    bool m_isExterior; // +0x118
};
SIZE_IS(CZone, 0x11C);
AT(CZone, m_unk_44, 0x44);
AT(CZone, m_unk_B0, 0xB0);
AT(CZone, m_isExterior, 0x118);
