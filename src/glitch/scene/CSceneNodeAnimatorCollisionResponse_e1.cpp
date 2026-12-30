#include "glitch/scene/CSceneNodeAnimatorCollisionResponse.h"
#include "functions.h"
#include "globals.h"

void glitch::scene::CSceneNodeAnimatorCollisionResponse::setGravity(const glitch::core::vector3df &value)
{
    m_gravity.X = value.X;
    m_gravity.Y = value.Y;
    m_gravity.Z = value.Z;
}
