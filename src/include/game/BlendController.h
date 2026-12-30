#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CustomSceneNodeAnimatorBlender.h"

// size 0x48
struct BlendController {
    struct Event;
    // size 0x8
    struct Event {
        bool operator<(const Event &other) const { return m_unk_4 < other.m_unk_4; }

        glitch::core::stringc m_unk_0; // +0x0
        float m_unk_4; // +0x4
    };
    BlendController(); // 0xb6f26
    HEADER_INLINE ~BlendController(); // 0xbf724
    void update(int); // 0xb6fa8
    void setWeight(int, float); // 0xb7074
    void setWeight(int, float *); // 0xb7098
    float getWeight(int); // 0xb70ac
    void setTransition(int, int); // 0xb70ce
    CustomSceneNodeAnimatorBlender *getRootAnimator(); // 0xb7102
    CustomSceneNodeAnimatorSet *getSetAnimator(int); // 0xb710e
    void init(CustomSceneNodeAnimatorBlender *, IComponent *); // 0xb7812
    void DeserializeWeights(CMemoryStream *); // 0xb7cc6
    void SerializeWeights(CMemoryStream *); // 0xb7d18
    void setSpeed(float); // 0xb80c6
    void syncWith(CustomSceneNodeAnimatorSet *, int); // 0xb82c2
    CustomSceneNodeAnimatorSet *findActiveAnimation(int); // 0xb83d4
    void updateSync(int); // 0xb84ae
    void sendEvenents(float, float); // 0xb8918
    void checkEvents(); // 0xb8a56
    void addEvent(const char *, float); // 0xb931e

    FORCE_INLINE CustomSceneNodeAnimatorBlender *getBlendAnimator(int index)
    {
        if (m_rootAnimator->m_unk_28[index]->getType() == glitch::scene::ESNAT_CUSTOM_BLENDER)
            return static_cast<CustomSceneNodeAnimatorBlender *>(m_rootAnimator->m_unk_28[index]);
        return NULL;
    }

    BlendController *m_blendController; // +0x0
    int m_unk_4; // +0x4
    int m_unk_8; // +0x8
    std::vector<float *> m_unk_C; // +0xC
    std::vector<float> m_unk_18; // +0x18
    std::vector<float> m_unk_24; // +0x24
    PlayerAnimationComponent *m_playerAnimationComponent; // +0x30
    std::vector<BlendController::Event> m_unk_34; // +0x34
    float m_unk_40; // +0x40
    CustomSceneNodeAnimatorBlender *m_rootAnimator; // +0x44
};
SIZE_IS(BlendController, 0x48);
AT(BlendController, m_blendController, 0x0);
AT(BlendController, m_unk_24, 0x24);
AT(BlendController, m_rootAnimator, 0x44);
SIZE_IS(BlendController::Event, 0x8);
AT(BlendController::Event, m_unk_0, 0x0);
AT(BlendController::Event, m_unk_4, 0x4);
