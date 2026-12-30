#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x30
struct CRollingBarrelComponent : IComponent {
    virtual ~CRollingBarrelComponent(); // slot +0x00 0x1507ce
    virtual int GetType() const; // slot +0x0C 0x15077a
    virtual void Load(CMemoryStream *); // slot +0x10 0x1507fe
    virtual void Init(); // slot +0x14 0x150e8e
    virtual IComponentBase *Update(int); // slot +0x20 0x150cec
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x150784
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x150e68

    CRollingBarrelComponent(CGameObject *); // 0x15087a
    void SetState(int); // 0x1508ba
    void StartRolling(); // 0x150daa

    CComponentRollingBarrel *m_componentRollingBarrel; // +0x10
    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    int m_unk_1C; // +0x1C
    glitch::scene::ISceneNode *m_sceneNode; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
};
SIZE_IS(CRollingBarrelComponent, 0x30);
AT(CRollingBarrelComponent, m_componentRollingBarrel, 0x10);
AT(CRollingBarrelComponent, m_sceneNode, 0x20);
AT(CRollingBarrelComponent, m_unk_2C, 0x2C);
