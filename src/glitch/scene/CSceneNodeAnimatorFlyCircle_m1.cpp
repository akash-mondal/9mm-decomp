// glitch/scene/CSceneNodeAnimatorFlyCircle_m1.cpp
#include "glitch/scene/CSceneNodeAnimatorFlyCircle.h"

namespace glitch { namespace scene {

static inline core::vector3df crossProduct(const core::vector3df &a, const core::vector3df &b)
{
    return core::vector3df(a.Z * (-b.Y) + a.Y * b.Z, a.X * (-b.Z) + a.Z * b.X, a.Y * (-b.X) + a.X * b.Y);
}

void CSceneNodeAnimatorFlyCircle::init()
{
    m_unk_18.normalize();

    if (m_unk_18.Y != 0.0f)
        m_unk_30 = *crossProduct(m_unk_18, core::vector3df(50.0f, 0.0f, 0.0f)).normalize();
    else
        m_unk_30 = *crossProduct(m_unk_18, core::vector3df(0.0f, 50.0f, 0.0f)).normalize();
    m_unk_24 = *crossProduct(m_unk_18, m_unk_30).normalize();
}

}}
