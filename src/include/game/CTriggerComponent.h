#pragma once
#include "std.h"
#include "fwd.h"
#include "game/ITriggerShape.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x30
struct CTriggerComponent : IComponent {
    virtual ~CTriggerComponent(); // slot +0x00 0xe5bf4
    virtual int GetType() const; // slot +0x0C 0xe5976
    virtual void Load(CMemoryStream *); // slot +0x10 0xe5e92
    virtual void Init(); // slot +0x14 0xe6486
    virtual void ResetComponent(); // slot +0x1C 0xe5b5c
    virtual void Update(int); // slot +0x20 0xe6238
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0xe5b9c
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0xe5b84

    CTriggerComponent(CGameObject *); // 0xe5e44
    void DoAction(int); // 0xe6172

    CComponentTrigger *m_componentTrigger; // +0x10
    CGameObject *m_gameObject; // +0x14
    int m_unk_18; // +0x18
    ITriggerShape *m_triggerShapeCylinder; // +0x1C
    int m_unk_20; // +0x20
    int m_unk_24; // +0x24
    int m_unk_28; // +0x28
    int m_unk_2C; // +0x2C
};
SIZE_IS(CTriggerComponent, 0x30);
AT(CTriggerComponent, m_componentTrigger, 0x10);
AT(CTriggerComponent, m_unk_20, 0x20);
AT(CTriggerComponent, m_unk_2C, 0x2C);
