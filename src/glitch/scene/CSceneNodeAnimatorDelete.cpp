#include "glitch/scene/CSceneNodeAnimatorDelete.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorDelete::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(5);
}

glitch::scene::CSceneNodeAnimatorDelete::~CSceneNodeAnimatorDelete()
{
}
