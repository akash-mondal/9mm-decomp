#include "game/CAnimationComponent.h"
#include "game/CComponentAnimated.h"
#include "game/CMemoryStream.h"
#include "glitch/collada/CSceneNodeAnimatorBlender.h"
#include <stdio.h>


extern "C" void _ZN19CAnimationComponentC2EP11CGameObject(CAnimationComponent *, CGameObject *);

extern "C" void _ZN19CAnimationComponentC1EP11CGameObject(CAnimationComponent *, CGameObject *);

template <>
void std::vector<glitch::collada::ISceneNodeAnimator *,
                 glitch::core::SAllocator<glitch::collada::ISceneNodeAnimator *> >::push_back(
    glitch::collada::ISceneNodeAnimator * const &);

extern "C" void _ZN19CAnimationComponentC1EP11CGameObject(
    CAnimationComponent *self, CGameObject *gameObject)
{
    _ZN19CAnimationComponentC2EP11CGameObject(self, gameObject);
}

static inline void AddAnimator(
    glitch::collada::CSceneNodeAnimatorBlender *blender,
    glitch::collada::ISceneNodeAnimator *animator)
{
    blender->m_unk_24 = true;
    animator->grab();
    blender->m_unk_28.push_back(animator);
}

void CAnimationComponent::InitBlender(
    glitch::collada::CSceneNodeAnimatorBlender *blender,
    glitch::collada::ISceneNodeAnimator *animator,
    glitch::collada::ISceneNodeAnimator *secondaryAnimator)
{
    AddAnimator(blender, animator);
    AddAnimator(blender, secondaryAnimator);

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
