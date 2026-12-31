#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CBullet.h"
#include "game/IComponent.h"
#include "game/IEventRecv.h"
#include "glitch/core/vector3d.h"

// something a projectile steers to; never created in the program, so only the place of GetPosition is known
struct IProjectileTarget {
    virtual void m_unk_v0() = 0; // slot +0x00
    virtual void m_unk_v1() = 0; // slot +0x04
    virtual void m_unk_v2() = 0; // slot +0x08
    virtual void m_unk_v3() = 0; // slot +0x0C
    virtual glitch::core::vector3df GetPosition() = 0; // slot +0x10
};
// size 0xAC
struct CProjectileComponent : IComponent, CBullet, IEventRecv {
    virtual ~CProjectileComponent(); // slot +0x00 0xda606
    virtual void OnEvent(int, const void *); // slot +0x08 0xd9ee2
    virtual int GetType() const; // slot +0x0C 0xd9cf8
    virtual void Load(CMemoryStream *); // slot +0x10 0xda6e6
    virtual void Init(); // slot +0x14 0xd9cea
    virtual void ReInit(); // slot +0x18 0xda0ae
    virtual void Update(int); // slot +0x20 0xda1ac
    virtual void onEvent(const IEvent *, const EventManager *); // slot +0x3C 0xd9ec2

    CProjectileComponent(CGameObject *); // 0xd9f84
    void Die(); // 0xd9d02

    CComponentProjectile *m_componentProjectile; // +0x6C
    IComponent *m_component; // +0x70
    CGameObject *m_unk_74; // +0x74
    int m_unk_78; // +0x78
    int m_unk_7C; // +0x7C
    int m_unk_80; // +0x80
    glitch::core::vector3df m_unk_84; // +0x84
    bool m_unk_90; // +0x90
    IProjectileTarget *m_unk_94; // +0x94
    CGameObject *m_gameObject; // +0x98
    const glitch::scene::ISceneNode *m_sceneNode; // +0x9C
    std::vector<const char *> m_unk_A0; // +0xA0
};
SIZE_IS(CProjectileComponent, 0xAC);
AT(CProjectileComponent, m_componentProjectile, 0x6C);
AT(CProjectileComponent, m_unk_84, 0x84);
AT(CProjectileComponent, m_unk_A0, 0xA0);
