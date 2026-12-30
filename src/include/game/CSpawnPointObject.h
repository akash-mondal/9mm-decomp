#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CGameObject.h"

// size 0x224
struct CSpawnPointObject : CGameObject {
    virtual ~CSpawnPointObject(); // slot +0x00 0xfe874
    virtual void Update(int); // slot +0x10 0xfe780
    virtual void Init(CZone *); // slot +0x1C 0xfe98e
    virtual void ReInit(CZone *); // slot +0x20 0xfe750
    virtual void ResetObject(); // slot +0x24 0xfe78a

    CSpawnPointObject(); // 0xfe8a4
    bool IsLevelStartPoint() const; // 0xfe72c
    bool IsForCops(); // 0xfe73e
    void Create(CMemoryStream *); // 0xfe794
    void SpawnedHere(); // 0xfe91e

    static unsigned char startPointSet[3]; // 0x518c35

    bool m_unk_20C; // +0x20C
    char pad_20D[11]; // +0x20D
    bool m_unk_218; // +0x218
    CTemplateSpawnpoint *m_templateSpawnpoint; // +0x21C
    int m_unk_220; // +0x220
};
SIZE_IS(CSpawnPointObject, 0x224);
AT(CSpawnPointObject, m_unk_20C, 0x20C);
AT(CSpawnPointObject, m_unk_220, 0x220);
