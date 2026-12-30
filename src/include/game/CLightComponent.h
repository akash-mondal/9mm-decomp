#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"

// size 0x24
struct CLightComponent : IComponent {
    virtual ~CLightComponent(); // slot +0x00 0xab2fc
    virtual void OnEvent(int, const void *); // slot +0x08 0xab19a
    virtual int GetType() const; // slot +0x0C 0xab148
    virtual void Load(CMemoryStream *); // slot +0x10 0xab38a
    virtual void Init(); // slot +0x14 0xab1e2
    virtual void ReInit(); // slot +0x18 0xab158
    virtual void ResetComponent(); // slot +0x1C 0xab152
    virtual void Update(int); // slot +0x20 0xab15e

    CLightComponent(CGameObject *); // 0xab202
    glitch::core::vector3df *GetPos(); // 0xab164
    float *GetColor(); // 0xab172
    float GetNear(); // 0xab17e
    float GetFar(); // 0xab18c

    CCustomLightSceneNode *m_customLightSceneNode; // +0x10
    CComponentLight *m_componentLight; // +0x14
    float m_color; // +0x18
    float m_unk_1C; // +0x1C
    float m_unk_20; // +0x20
};
SIZE_IS(CLightComponent, 0x24);
AT(CLightComponent, m_customLightSceneNode, 0x10);
AT(CLightComponent, m_color, 0x18);
AT(CLightComponent, m_unk_20, 0x20);
