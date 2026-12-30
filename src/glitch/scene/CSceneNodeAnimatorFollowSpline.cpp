#include "glitch/scene/CSceneNodeAnimatorFollowSpline.h"
#include "functions.h"
#include "globals.h"

glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE glitch::scene::CSceneNodeAnimatorFollowSpline::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE>(2);
}
