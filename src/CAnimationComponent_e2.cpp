#include "game/CAnimationComponent.h"
#include "game/CComponentAnimated.h"
#include "game/CMemoryStream.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"
#include <stdio.h>


void CAnimationComponent::InitBlender(
    glitch::collada::CSceneNodeAnimatorBlender *blender,
    glitch::collada::ISceneNodeAnimator *animator,
    glitch::collada::ISceneNodeAnimator *secondaryAnimator)
{
    blender->addAnimator(animator);
    blender->addAnimator(secondaryAnimator);

    blender->compile(NULL);
    blender->m_unk_34[0] = 1.0f;
    blender->m_unk_34[1] = 0.0f;
}

void CAnimationComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL) {
        m_componentAnimated = new CComponentAnimated();
        m_componentAnimated->Load(stream);
    } else {
        m_componentAnimated = static_cast<CComponentAnimated *>(m_unk_8);
    }

    if (m_componentAnimated == NULL) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x82,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/AnimationComponent.cpp");
    }

    ConstructAnimators();
}
