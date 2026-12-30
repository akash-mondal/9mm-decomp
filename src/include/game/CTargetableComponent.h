#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/IComponent.h"
#include "game/IEventRecv.h"

// size 0x54
struct CTargetableComponent : IComponent, IEventRecv {
    virtual ~CTargetableComponent(); // slot +0x00 0xe1f84
    virtual void OnEvent(int, const void *); // slot +0x08 0xe2170
    virtual int GetType() const; // slot +0x0C 0xe1cc2
    virtual void Load(CMemoryStream *); // slot +0x10 0xe4b1c
    virtual void Init(); // slot +0x14 0xe333c
    virtual void ReInit(); // slot +0x18 0xe1f52
    virtual void ResetComponent(); // slot +0x1C 0xe1cbc
    virtual IComponentBase *Update(int); // slot +0x20 0xe227e
    virtual unsigned int onEvent(const IEvent *, const EventManager *); // slot +0x3C 0xe384c

    CTargetableComponent(CGameObject *); // 0xe2060
    void ReinitCollisionBodies(int, float); // 0xe1ccc
    bool IsFriendly() const; // 0xe1d76
    bool IsTargetableForPlayer() const; // 0xe1d86
    bool IsNonHumanEnemy() const; // 0xe1d9e
    void CommonInit(); // 0xe1ea2
    void ModifyEffectForLargerBlood(CEffectComponent *, int); // 0xe2392
    bool CheckCollisionWithRay(const Capsule &, TTarget &, bool, bool); // 0xe24ac
    bool IsTargetableBy(CGameObject *); // 0xe367e

    static int m_bloodParticlesPlayedAfterLastMissed; // 0x518c08

    CComponentTargetable *m_componentTargetable; // +0x14
    std::vector<CCollisionBody *> m_unk_18; // +0x18
    bool m_unk_24; // +0x24
    bool m_unk_25; // +0x25
    bool m_unk_26; // +0x26
    bool m_unk_27; // +0x27
    int m_unk_28; // +0x28
    glitch::scene::ISceneNode *m_sceneNode; // +0x2C
    int m_unk_30; // +0x30
    int m_unk_34; // +0x34
    std::vector<int> m_unk_38; // +0x38
    CFpsParticleSizeAffector *m_unk_44; // +0x44
    CFpsParticleSizeAffector *m_unk_48; // +0x48
    bool m_unk_4C; // +0x4C
    bool m_unk_4D; // +0x4D
    int m_unk_50; // +0x50
};
SIZE_IS(CTargetableComponent, 0x54);
AT(CTargetableComponent, m_componentTargetable, 0x14);
AT(CTargetableComponent, m_unk_30, 0x30);
AT(CTargetableComponent, m_unk_50, 0x50);
