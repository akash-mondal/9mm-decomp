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
        int m_unk_20; // +0x0
        int m_unk_24; // +0x4
        int m_unk_28; // +0x8
        int m_unk_2C; // +0xC
        float m_unk_30; // +0x10
        bool m_unk_34; // +0x14
        int m_unk_38; // +0x18
        int m_unk_3C; // +0x1C
        bool m_unk_40; // +0x20
        float m_unk_44; // +0x24
        float m_unk_48; // +0x28
        float m_unk_4C; // +0x2C
        CustomSceneNodeAnimatorSet *m_customSceneNodeAnimatorSet; // +0x30
        glitch::collada::CTimelineController *m_timelineController; // +0x34
        glitch::collada::CEventsManager *m_eventsManager; // +0x38
    };

    glitch::scene::ISceneNode *m_unk_10; // +0x10
    void SetLoop(bool loop)
    {
        if (m_unk_14)
            m_unk_34 = loop;
    }
    void SetSpeed(float speed)
    {
        if (m_unk_14) {
            const bool wasReverse = m_unk_30 < 0.0f;
            m_unk_30 = speed;
            if ((m_unk_30 < 0.0f) != wasReverse)
                m_unk_3C = m_unk_24 - 1 - m_unk_3C;
        }
    }

    int m_unk_14; // +0x14
    int m_unk_18; // +0x18
    glitch::collada::CAnimationSet *m_animationSet; // +0x1C
    union {
        SAnimationController m_controllers[4]; // +0x20
        struct {
            int m_unk_20; // +0x20
            int m_unk_24; // +0x24
            int m_unk_28; // +0x28
            int m_unk_2C; // +0x2C
            float m_unk_30; // +0x30
            bool m_unk_34; // +0x34
            int m_unk_38; // +0x38
            int m_unk_3C; // +0x3C
            bool m_unk_40; // +0x40
            float m_unk_44; // +0x44
            float m_unk_48; // +0x48
            float m_unk_4C; // +0x4C
            CustomSceneNodeAnimatorSet *m_customSceneNodeAnimatorSet; // +0x50
            glitch::collada::CTimelineController *m_timelineController; // +0x54
            glitch::collada::CEventsManager *m_eventsManager; // +0x58
            int m_unk_5C; // +0x5C
            int m_unk_60; // +0x60
            int m_unk_64; // +0x64
            int m_unk_68; // +0x68
            float m_unk_6C; // +0x6C
            bool m_unk_70; // +0x70
            int m_unk_74; // +0x74
            int m_unk_78; // +0x78
            bool m_unk_7C; // +0x7C
            float m_unk_80; // +0x80
            float m_unk_84; // +0x84
            float m_unk_88; // +0x88
            glitch::collada::ISceneNodeAnimator *m_unk_8C; // +0x8C
            char pad_90[8]; // +0x90
            int m_unk_98; // +0x98
            char pad_9C[44]; // +0x9C
            glitch::collada::ISceneNodeAnimator *m_unk_C8; // +0xC8
            char pad_CC[8]; // +0xCC
            int m_unk_D4; // +0xD4
            char pad_D8[44]; // +0xD8
            glitch::collada::ISceneNodeAnimator *m_unk_104; // +0x104
            char pad_108[8]; // +0x108
        };
    };
    glitch::collada::CSceneNodeAnimatorBlender *m_unk_110[4]; // +0x110
    int m_unk_120; // +0x120
    int m_unk_124; // +0x124
    int m_unk_128; // +0x128
    int m_unk_12C; // +0x12C
    glitch::collada::ISceneNodeAnimator *m_unk_130; // +0x130
    glitch::collada::ISceneNodeAnimator *m_unk_134; // +0x134
    glitch::collada::ISceneNodeAnimator *m_unk_138; // +0x138
    glitch::collada::CSceneNodeAnimatorBlender *m_unk_13C; // +0x13C
    int m_unk_140; // +0x140
    bool m_unk_144; // +0x144
    char pad_145[3]; // +0x145
    int m_unk_148; // +0x148
    float m_unk_14C; // +0x14C
    float m_unk_150; // +0x150
    float m_unk_154; // +0x154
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
AT(CAnimationComponent, m_unk_7C, 0x7C);
AT(CAnimationComponent, m_gameObject, 0x224);
