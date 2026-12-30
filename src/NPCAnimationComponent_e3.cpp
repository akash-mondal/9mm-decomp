#include "game/NPCAnimationComponent.h"
#include "game/CContainerAnimFile.h"
#include "game/CComponentNPCAnimated.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CustomSceneNodeAnimatorSet.h"
#include "glitch/core/vector3d.h"

void NPCAnimationComponent::GetMotionVector(int animationId,
                                             glitch::core::vector3df &motion)
{
    if (m_unk_18C && m_unk_13C && m_unk_140 >= 0) {
        int clipStart = m_unk_18C->getClipStart(animationId);
        int clipEnd = m_unk_18C->getClipEnd(animationId);
        glitch::core::vector3df start(0.0f, 0.0f, 0.0f);
        glitch::core::vector3df end(0.0f, 0.0f, 0.0f);

        m_unk_18C->getAnimationValue(m_unk_140, clipStart, &start);
        m_unk_18C->getAnimationValue(m_unk_140, clipEnd, &end);
        motion.X = end.X - start.X;
        motion.Y = end.Y - start.Y;
        motion.Z = end.Z - start.Z;
        return;
    }

    motion.X = 0.0f;
    motion.Y = 0.0f;
    motion.Z = 0.0f;
}

void NPCAnimationComponent::PlayAnimation(const char *animationName,
                                          int animationSet, bool loop)
{
    int animationId = m_unk_18C->getAnimationId(animationName);
    if (animationId >= 0)
        PlayAnimation(animationId, animationSet, loop, 1.0f);
}

__attribute__((always_inline))
NPCAnimationComponent::NPCAnimationComponent(CGameObject *gameObject)
    : PlayerAnimationComponent(gameObject)
{
}

void NPCAnimationComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentNPCAnimated = new CComponentNPCAnimated();
        m_componentNPCAnimated->Load(stream);
    } else {
        m_componentNPCAnimated =
            static_cast<CComponentNPCAnimated *>(IComponent::m_unk_8);
    }

    if (!m_componentNPCAnimated) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x389,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/NPCAnimationComponent.cpp");
    }

    ConstructAnimators();
}
