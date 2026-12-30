#include "glitch/scene/CSceneNodeAnimatorCollisionResponse.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/os/Timer.h"

void glitch::scene::CSceneNodeAnimatorCollisionResponse::setSlidingSpeed(float value)
{
    m_slidingSpeed = value;
}

float glitch::scene::CSceneNodeAnimatorCollisionResponse::getSlidingSpeed() const
{
    return m_slidingSpeed;
}
