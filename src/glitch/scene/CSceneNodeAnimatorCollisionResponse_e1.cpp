#include "glitch/scene/CSceneNodeAnimatorCollisionResponse.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/ITriangleSelector.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/os/Timer.h"

void glitch::scene::CSceneNodeAnimatorCollisionResponse::setGravity(const glitch::core::vector3df &value)
{
    m_gravity.X = value.X;
    m_gravity.Y = value.Y;
    m_gravity.Z = value.Z;
}

glitch::scene::ITriangleSelector *glitch::scene::CSceneNodeAnimatorCollisionResponse::getWorld() const
{
    return m_world;
}

float glitch::scene::CSceneNodeAnimatorCollisionResponse::getSlidingSpeed() const
{
    return m_slidingSpeed;
}

void glitch::scene::CSceneNodeAnimatorCollisionResponse::setSlidingSpeed(float value)
{
    m_slidingSpeed = value;
}

bool glitch::scene::CSceneNodeAnimatorCollisionResponse::isFalling() const
{
    return m_isFalling;
}

void glitch::scene::CSceneNodeAnimatorCollisionResponse::setEllipsoidTranslation(const glitch::core::vector3df &value)
{
    m_ellipsoidTranslation.X = value.X;
    m_ellipsoidTranslation.Y = value.Y;
    m_ellipsoidTranslation.Z = value.Z;
}

void glitch::scene::CSceneNodeAnimatorCollisionResponse::setEllipsoidRadius(const glitch::core::vector3df &value)
{
    m_ellipsoidRadius.X = value.X;
    m_ellipsoidRadius.Y = value.Y;
    m_ellipsoidRadius.Z = value.Z;
}

void glitch::scene::CSceneNodeAnimatorCollisionResponse::setWorld(glitch::scene::ITriangleSelector *value)
{
    m_isFalling = 0;
    unsigned int number = glitch::os::Timer::getTime();
    m_unk_48 = number;
    m_unk_4C = number;
    if (m_world) {
        reinterpret_cast<glitch::IReferenceCounted *>(m_world)->drop();
    }
    m_world = value;
    if (value) {
        value->m_unk_4 = value->m_unk_4 + 1;
    }
}
