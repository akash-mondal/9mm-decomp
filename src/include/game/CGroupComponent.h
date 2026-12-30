#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x1C
struct CGroupComponent : IComponent {
    virtual ~CGroupComponent(); // slot +0x00 0xa1162
    virtual int GetType() const; // slot +0x0C 0xa110c
    virtual void Load(CMemoryStream *); // slot +0x10 0xa1192
    virtual void Init(); // slot +0x14 0xa1116
    virtual void ReInit(); // slot +0x18 0xa11e4
    virtual void ResetComponent(); // slot +0x1C 0xa1124
    virtual IComponentBase *Update(int); // slot +0x20 0xa112a

    CGroupComponent(CGameObject *); // 0xa130e

    CComponentEnemyGroup *m_componentEnemyGroup; // +0x10
    int m_unk_14; // +0x14
    CAIGroup *m_caiGroup; // +0x18
};
SIZE_IS(CGroupComponent, 0x1C);
AT(CGroupComponent, m_componentEnemyGroup, 0x10);
AT(CGroupComponent, m_caiGroup, 0x18);
