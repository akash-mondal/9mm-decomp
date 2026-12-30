#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CBullet.h"
#include "game/IComponent.h"
#include "game/IEventRecv.h"
#include "glitch/core/vector3d.h"

// size 0xCC
struct CBulletComponent : IComponent, CBullet, IEventRecv {
    virtual ~CBulletComponent(); // slot +0x00 0x73c82
    virtual int GetType() const; // slot +0x0C 0x7395c
    virtual void Load(CMemoryStream *); // slot +0x10 0x73a84
    virtual void Init(); // slot +0x14 0x73966
    virtual void ReInit(); // slot +0x18 0x73aea
    virtual void ResetComponent(); // slot +0x1C 0x7392a
    virtual IComponentBase *Update(int); // slot +0x20 0x74e66
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x3C 0x73a2e

    CBulletComponent(CGameObject *); // 0x73d6a
    int GetWeaponType(); // 0x73974
    bool HasDodgedThisBullet(); // 0x73982
    void SetBulletDodged(bool); // 0x73992
    int GetSenderTeam() const; // 0x739a4
    void Remove(); // 0x739dc
    void TriggerExplosion(CGameObject *); // 0x73f50
    static void Launch(const glitch::core::vector3df &, const glitch::core::vector3df &, bool, int, CGameObject *, glitch::core::vector3df, int, float, bool, int, bool); // 0x740ac
    void DamageSingleObject(CGameObject *); // 0x74850
    void ApplySplashDamage(); // 0x74c56
    void OnEnemyHit(); // 0x74e0c

    CComponentBullet *m_componentBullet; // +0x6C
    CBulletSceneNode *m_bulletSceneNode; // +0x70
    CGameObject *m_unk_74; // +0x74
    unsigned int m_unk_78; // +0x78
    glitch::core::vector3df m_unk_7C; // +0x7C
    float m_unk_88; // +0x88
    float m_unk_8C; // +0x8C
    float m_unk_90; // +0x90
    float m_unk_94; // +0x94
    float m_unk_98; // +0x98
    float m_unk_9C; // +0x9C
    int m_unk_A0; // +0xA0
    int m_unk_A4; // +0xA4
    int m_unk_A8; // +0xA8
    bool m_unk_AC; // +0xAC
    bool m_unk_AD; // +0xAD
    CGameObject *m_unk_B0; // +0xB0
    int m_unk_B4; // +0xB4
    int m_unk_B8; // +0xB8
    int m_unk_BC; // +0xBC
    int m_weaponType; // +0xC0
    bool m_unk_C4; // +0xC4
    bool m_hasDodgedThisBullet; // +0xC5
    bool m_unk_C6; // +0xC6
    CGameObject *m_unk_C8; // +0xC8
};
SIZE_IS(CBulletComponent, 0xCC);
AT(CBulletComponent, m_componentBullet, 0x6C);
AT(CBulletComponent, m_unk_A4, 0xA4);
AT(CBulletComponent, m_unk_C8, 0xC8);
