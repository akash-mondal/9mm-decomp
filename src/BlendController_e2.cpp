#include "game/BlendController.h"
#include "game/CustomSceneNodeAnimatorBlender.h"
#include "game/PlayerAnimationComponent.h"
#include "glitch/collada/CTimelineController.h"
#include <algorithm>

bool operator<(const BlendController::Event &lhs, const BlendController::Event &rhs)
{
    return lhs.m_unk_4 < rhs.m_unk_4;
}

glitch::collada::ISceneNodeAnimator *BlendController::findActiveAnimation(int type)
{
    BlendController *controller = this;
    if (type < 0) {
        type = controller->m_unk_4;
        if (type < 0)
            return NULL;

        while (controller->m_blendController)
            controller = controller->m_blendController;
    }

    for (int i = 0; i < static_cast<int>(controller->m_unk_8); ++i) {
        if (!(controller->m_rootAnimator->m_unk_34[i] > 0.0f))
            continue;

        glitch::collada::ISceneNodeAnimator *animator = controller->getSetAnimator(i);
        if (animator) {
            if (type == controller->m_unk_4)
                return animator;
            continue;
        }

        if (controller->m_rootAnimator->m_unk_28[i]->getType() == 0xc) {
            CustomSceneNodeAnimatorBlender *blender =
                static_cast<CustomSceneNodeAnimatorBlender *>(controller->m_rootAnimator->m_unk_28[i]);
            if (blender) {
                if (blender->m_blendController) {
                    glitch::collada::ISceneNodeAnimator *active =
                        blender->m_blendController->findActiveAnimation(type);
                    if (active)
                        return active;
                }
            }
        }
    }

    return NULL;
}

void BlendController::sendEvenents(float from, float to)
{
    Event first = { "", from };
    Event last = { "", to };
    int firstIndex = std::upper_bound(m_unk_34.begin(), m_unk_34.end(), first) - m_unk_34.begin();
    int lastIndex = std::upper_bound(m_unk_34.begin(), m_unk_34.end(), last) - m_unk_34.begin();

    for (int i = firstIndex; i < lastIndex; ++i)
        m_playerAnimationComponent->HandleEvents(m_unk_34[i].m_unk_0.c_str());
}

void BlendController::checkEvents()
{
    glitch::collada::ISceneNodeAnimator *activeSet = NULL;

    for (int i = 0; i < static_cast<int>(m_unk_8); ++i) {
        if (!(m_rootAnimator->m_unk_34[i] > 0.0f))
            continue;

        if (m_rootAnimator->m_unk_28[i]->getType() == 0xc) {
            CustomSceneNodeAnimatorBlender *blender =
                static_cast<CustomSceneNodeAnimatorBlender *>(m_rootAnimator->m_unk_28[i]);
            if (blender) {
                if (blender->m_blendController)
                    blender->m_blendController->checkEvents();
            }
        }

        if (!activeSet && m_rootAnimator->m_unk_28[i]->getType() == 0xb)
            activeSet = m_rootAnimator->m_unk_28[i];
    }

    if (m_unk_34.size() == 0)
        return;
    if (!activeSet)
        return;

    glitch::collada::CTimelineController *timeline =
        static_cast<glitch::collada::CTimelineController *>(activeSet->getTimelineCtrl());
    float time = (timeline->m_unk_2C - timeline->m_unk_20) / timeline->m_unk_24;

    if (timeline->m_unk_40 == 0) {
        sendEvenents(m_unk_40, time);
    } else if (timeline->m_unk_40 == 1) {
        sendEvenents(m_unk_40, 1.0f);
        sendEvenents(-0.001f, time);
    }

    m_unk_40 = time;
}

void BlendController::addEvent(const char *name, float time)
{
    Event event = { name, time };
    m_unk_34.push_back(event);
    std::sort(m_unk_34.begin(), m_unk_34.end());
}

BlendController::~BlendController()
{
}
