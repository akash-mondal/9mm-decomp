#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentListenerArray.h"
#include "game/IComponent.h"
#include "glitch/core/quaternion.h"

// size 0x228
struct CAnimationComponent : IComponent {
    virtual ~CAnimationComponent(); // slot +0x00 0x831e6
    virtual int GetType() const; // slot +0x0C 0x82baa
    virtual void Load(CMemoryStream *); // slot +0x10 0x8490e
    virtual void Init(); // slot +0x14 0x83318
    virtual void ReInit(); // slot +0x18 0x832f2
    virtual void ResetComponent(); // slot +0x1C 0x82ba4
    virtual void Update(int); // slot +0x20 0x83f30
    virtual void SaveSave(CMemoryStream *); // slot +0x2C 0x82e32
    virtual void SaveLoad(CMemoryStream *); // slot +0x30 0x8310a

    CAnimationComponent(CGameObject *); // 0x83500
    HEADER_INLINE void PlayAnimation(const char *, int); // 0x6c336
    bool UpdateAnimationController(int, int); // 0x82bb4
    void RotateHeadTo(CGameObject *); // 0x82de4
    static bool IsCurrentAnimationFinished(void *); // 0x82e00
    void PlayAnimationOnController(int, int); // 0x82e84
    void PlayAnimation(int, int); // 0x82fca
    int GetAnimnationIdFromName(const char *); // 0x83160
    void InitBlender(glitch::collada::CSceneNodeAnimatorBlender *, glitch::collada::ISceneNodeAnimator *, glitch::collada::ISceneNodeAnimator *); // 0x836c8
    void ConstructAnimators(); // 0x83754
    void UpdateHeadRotation(); // 0x83c28
    void HandleEvents(const char *); // 0x8468c

    struct SAnimationController {
        bool IsFinished() const { return m_unk_40 && !m_unk_34; }
        int GetTime() const { return m_unk_30 >= 0.0f ? m_unk_28 + m_unk_3C : m_unk_2C - m_unk_3C; }

        int m_unk_20; // +0x0
        int m_unk_24; // +0x4
        int m_unk_28; // +0x8
        int m_unk_2C; // +0xC
        float m_unk_30; // +0x10
        bool m_unk_34; // +0x14
        int m_unk_38; // +0x18
        int m_unk_3C; // +0x1C
        bool m_unk_40; // +0x20
        glitch::core::vector3df m_unk_44; // +0x24
        CustomSceneNodeAnimatorSet *m_customSceneNodeAnimatorSet; // +0x30
        glitch::collada::CTimelineController *m_timelineController; // +0x34
        glitch::collada::CEventsManager *m_eventsManager; // +0x38
    };

    glitch::scene::ISceneNode *m_unk_10; // +0x10
    bool IsAnimationFinished() const { return m_unk_14 ? m_controllers[0].IsFinished() : true; }
    void SetLoop(bool loop)
    {
        if (m_unk_14)
            m_controllers[0].m_unk_34 = loop;
    }
    void SetSpeed(float speed)
    {
        if (m_unk_14) {
            const bool wasReverse = m_controllers[0].m_unk_30 < 0.0f;
            m_controllers[0].m_unk_30 = speed;
            if ((m_controllers[0].m_unk_30 < 0.0f) != wasReverse)
                m_controllers[0].m_unk_3C = m_controllers[0].m_unk_24 - 1 - m_controllers[0].m_unk_3C;
        }
    }

    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::collada::CAnimationSet *m_animationSet; // +0x1C
    SAnimationController m_controllers[4]; // +0x20
    glitch::collada::CSceneNodeAnimatorBlender *m_unk_110[3]; // +0x110
    glitch::collada::CSceneNodeAnimatorBlender *m_unk_11C; // +0x11C
    int m_unk_120[4]; // +0x120
    glitch::collada::ISceneNodeAnimator *m_unk_130; // +0x130
    glitch::collada::ISceneNodeAnimator *m_unk_134; // +0x134
    glitch::collada::ISceneNodeAnimator *m_unk_138; // +0x138
    glitch::scene::ISceneNode *m_unk_13C; // +0x13C
    int m_unk_140; // +0x140
    bool m_unk_144; // +0x144
    char pad_145[3]; // +0x145
    int m_unk_148; // +0x148
    glitch::core::vector3df m_unk_14C; // +0x14C
    bool m_unk_158; // +0x158
    char pad_159[7]; // +0x159
    glitch::core::quaternion m_quaternion; // +0x160
    CComponentListenerArray m_unk_170; // +0x170
    CComponentListenerArray m_unk_1A4; // +0x1A4
    CComponentListenerArray m_unk_1D8; // +0x1D8
    int m_unk_20C; // +0x20C
    int m_unk_210; // +0x210
    int m_unk_214; // +0x214
    CComponentAnimated *m_componentAnimated; // +0x218
    CCollisionComponent *m_collisionComponent; // +0x21C
    glitch::scene::ISceneNode *m_unk_220; // +0x220
    CGameObject *m_gameObject; // +0x224
};
SIZE_IS(CAnimationComponent, 0x228);
AT(CAnimationComponent, m_unk_10, 0x10);
AT(CAnimationComponent, m_gameObject, 0x224);
