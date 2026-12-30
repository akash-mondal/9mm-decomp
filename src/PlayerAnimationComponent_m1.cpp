#include "game/PlayerAnimationComponent.h"
#include "game/BlendController.h"
#include "game/CGameObject.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/CustomSceneNodeAnimatorMixer.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

namespace glitch {
namespace core {
char *tolower(char *, const char *);
}
}

static bool StartsWith4(const char *text, const char *prefix)
{
    for (int i = 0; i < 4; ++i) {
        if (text[i] != prefix[i]) {
            return false;
        }
    }
    return true;
}

void PlayerAnimationComponent::HandleEvents(const char *eventName)
{
    for (int i = 0; i < m_unk_108.m_unk_30; ++i) {
        m_unk_108.pad_0[i]->OnEvent(5, &eventName);
    }

    if (StartsWith4(eventName, "SFX_") || StartsWith4(eventName, "sfx_")) {
        glitch::core::stringc soundName(eventName);
        glitch::core::tolower(&soundName[0], &soundName[0]);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->Play(
            soundName.c_str(), IComponent::m_gameObject->m_unk_58, 0, false);
    }

    if (StartsWith4(eventName, "ENV_") || StartsWith4(eventName, "env_")) {
        glitch::core::stringc eventSoundName(eventName);
        glitch::core::tolower(&eventSoundName[0], &eventSoundName[0]);
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->PlayEvent(
            eventSoundName.c_str(), IComponent::m_gameObject->m_unk_58, 0);
    }
}

void PlayerAnimationComponent::updateAnimationTree(int dt)
{
    m_unk_7C[m_unk_14C]->updateSync(m_unk_168);

    for (unsigned int i = 0; i < m_unk_7C.size(); ++i) {
        m_unk_7C[i]->update(dt);
    }

    m_unk_16C = false;
    m_unk_16D = false;
    m_unk_16E = false;
    m_unk_168 += dt;

    for (int i = 0; i < 5; ++i) {
        m_customSceneNodeAnimatorBlender->m_unk_34[i] = 0.0f;
    }

    updateFlatTree(m_unk_7C[m_unk_14C]->m_rootAnimator, 1.0f);
    m_customSceneNodeAnimatorMixer->animateNode(NULL, m_unk_168);

    m_unk_150 = 0.0f;
    m_unk_154 = 0.0f;
    m_unk_158 = 0.0f;

    for (int i = 0; i < 5; ++i) {
        if (m_customSceneNodeAnimatorBlender->m_unk_34[i] > 0.0f && m_unk_68[i]) {
            CustomSceneNodeAnimatorSet *src =
                static_cast<CustomSceneNodeAnimatorSet *>(
                    m_customSceneNodeAnimatorBlender->m_unk_28[i]);
            m_unk_68[i]->duplicate(src);
            glitch::core::vector3df offset = src->getMotionNodeOffset();
            float weight = m_customSceneNodeAnimatorBlender->m_unk_34[i];
            m_unk_150 += weight * offset.X;
            m_unk_154 += weight * offset.Y;
            m_unk_158 += weight * offset.Z;
        }
    }

    m_unk_7C[m_unk_14C]->checkEvents();
}

void PlayerAnimationComponent::SetupCustomEvents()
{
    if (m_unk_1A4) {
        return;
    }
    m_unk_1A4 = true;

    const int stepStates[5] = { 4, 5, 7, 16, 17 };
    for (int i = 0; i < 5; ++i) {
        int state = stepStates[i];
        if (state == 16) {
            m_unk_7C[16]->addEvent("MC_SND_STEP", 3.0f / 44.0f);
            m_unk_7C[16]->addEvent("MC_SND_STEP", 3.0f / 44.0f + 0.5f);
        } else if (state == 17) {
            for (int step = 0; step < 4; ++step) {
                m_unk_7C[17]->addEvent("MC_SND_STEP", 3.0f / 44.0f + step * 0.25f);
            }
        } else {
            m_unk_7C[state]->addEvent("MC_SND_STEP", 1.0f / 14.0f);
            m_unk_7C[state]->addEvent("MC_SND_STEP", 1.0f / 14.0f + 0.5f);
        }
    }

    m_unk_7C[18]->addEvent("JUMP_SLOW_START", 0.09f);
    m_unk_7C[18]->addEvent("MC_BODY_ROLL", 0.5f);
    m_unk_7C[21]->addEvent("FREE_LOOK_FALL_ALMOST_DONE", 0.5f);
    m_unk_7C[19]->addEvent("SPECIAL_JUMP_START_CAMERA_ROTATE", 0.91f);
    m_unk_7C[20]->addEvent("SPECIAL_JUMP_START_CAMERA_ROTATE", 0.91f);
}
