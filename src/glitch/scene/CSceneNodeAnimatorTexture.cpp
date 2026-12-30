#include "glitch/scene/CSceneNodeAnimatorTexture.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorTexture::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(4);
}

void glitch::scene::CSceneNodeAnimatorTexture::updateTime(unsigned int value)
{
}
