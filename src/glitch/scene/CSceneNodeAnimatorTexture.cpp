#include "glitch/scene/CSceneNodeAnimatorTexture.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ISceneNodeAnimator.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorTexture::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(4);
}

void glitch::scene::CSceneNodeAnimatorTexture::updateTime(unsigned int value)
{
}

glitch::scene::ISceneNodeAnimator *glitch::scene::CSceneNodeAnimatorTexture::createClone()
{
    glitch::scene::CSceneNodeAnimatorTexture *sceneNodeAnimatorTexture = new glitch::scene::CSceneNodeAnimatorTexture(m_unk_C, m_timePerFrame, m_loop, m_unk_1C);
    return sceneNodeAnimatorTexture;
}
