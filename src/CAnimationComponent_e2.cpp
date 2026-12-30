#include "game/CAnimationComponent.h"
#include "game/CComponentAnimated.h"
#include "game/CMemoryStream.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"
#include <stdio.h>


extern "C" void CAnimationComponentC2(CAnimationComponent *, CGameObject *);
#pragma redefine_extname CAnimationComponentC2 __ZN19CAnimationComponentC2EP11CGameObject

extern "C" void CAnimationComponentC1(CAnimationComponent *, CGameObject *);
#pragma redefine_extname CAnimationComponentC1 __ZN19CAnimationComponentC1EP11CGameObject

extern "C" void CAnimationComponentC1(CAnimationComponent *self,
                                       CGameObject *gameObject)
{
    CAnimationComponentC2(self, gameObject);
}

void CAnimationComponent::InitBlender(
    glitch::collada::CSceneNodeAnimatorBlender *blender,
    glitch::collada::ISceneNodeAnimator *animator,
    glitch::collada::ISceneNodeAnimator *secondaryAnimator)
{
    blender->m_unk_24 = true;
    animator->grab();
    blender->m_unk_28.push_back(animator);

    blender->m_unk_24 = true;
    secondaryAnimator->grab();
    blender->m_unk_28.push_back(secondaryAnimator);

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
