#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x14
struct CEnemySoundsComponent : IComponent {
    virtual ~CEnemySoundsComponent(); // slot +0x00 0x167212
    HEADER_INLINE virtual int GetType() const; // slot +0x0C 0x167392
    virtual void Load(CMemoryStream *); // slot +0x10 0x16724e
    virtual void Init(); // slot +0x14 0x167174
    virtual void ReInit(); // slot +0x18 0x16717a
    virtual void ResetComponent(); // slot +0x1C 0x167180
    virtual void Update(int); // slot +0x20 0x167186
    HEADER_INLINE virtual void Enable(bool); // slot +0x38 0x16739c

    CEnemySoundsComponent(CGameObject *); // 0x16736e
    void PlayDieSound() const; // 0x16718c
    void PlayHurtSound() const; // 0x1672c6
    void PlayTalkSound() const; // 0x16730a

    CComponentEnemySounds *m_componentEnemySounds; // +0x10
};
SIZE_IS(CEnemySoundsComponent, 0x14);
AT(CEnemySoundsComponent, m_componentEnemySounds, 0x10);
