// BlendController_m1.cpp
#include "game/BlendController.h"

struct ISceneNodeAnimatorLite {
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual int getType() const; // +0x24
};

struct CustomSceneNodeAnimatorBlender {
    char pad_0[0x28];
    std::vector<ISceneNodeAnimatorLite *, glitch::core::SAllocator<ISceneNodeAnimatorLite *> > m_animators; // +0x28
    std::vector<float, glitch::core::SAllocator<float> > m_weights; // +0x34
    char pad_40[0x40];
    BlendController *m_blendController; // +0x80
};

void BlendController::updateSync(int time)
{
    bool syncedSelf = false;
    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        CustomSceneNodeAnimatorBlender *childBlender = (m_rootAnimator->m_animators[i]->getType() == 0xc)
            ? reinterpret_cast<CustomSceneNodeAnimatorBlender *>(m_rootAnimator->m_animators[i])
            : 0;

        if (m_rootAnimator->m_weights[i] <= 0.0f) {
            float weight = m_unk_C[i] ? *m_unk_C[i] : m_unk_18[i];
            if (weight > 0.0f) {
                if (childBlender && childBlender->m_blendController) {
                    CustomSceneNodeAnimatorSet *active = reinterpret_cast<CustomSceneNodeAnimatorSet *>(childBlender->m_blendController->findActiveAnimation(-1));
                    childBlender->m_blendController->syncWith(active, time);
                } else if (!syncedSelf) {
                    if (m_rootAnimator->m_animators[i]->getType() == 0xb
                        && m_rootAnimator->m_animators[i]) {
                        CustomSceneNodeAnimatorSet *active = reinterpret_cast<CustomSceneNodeAnimatorSet *>(findActiveAnimation(-1));
                        syncWith(active, time);
                        syncedSelf = true;
                    }
                }
            }
        }

        float weight = m_unk_C[i] ? *m_unk_C[i] : m_unk_18[i];
        if (weight > 0.0f && childBlender && childBlender->m_blendController)
            childBlender->m_blendController->updateSync(time);
    }
}
