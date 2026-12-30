#include "game/CTriggerShapeBox.h"
#include "game/CComponentBuiltinBox.h"
#include "game/CGameObject.h"
#include "game/Capsule.h"
#include "glitch/core/line3d.h"

extern void *g_005227d8;

static inline glitch::core::matrix4::eConstructor InitializeTriggerBox(glitch::core::aabbox3df &box)
{
    box.MinEdge.X = -1.0f;
    box.MinEdge.Y = -1.0f;
    box.MinEdge.Z = -1.0f;
    box.MaxEdge.X = 1.0f;
    box.MaxEdge.Y = 1.0f;
    box.MaxEdge.Z = 1.0f;
    return glitch::core::matrix4::E_CONSTRUCTOR_2;
}

CTriggerShapeBox::CTriggerShapeBox(CGameObject *object, const CComponentBuiltinBox *component)
    : m_unk_1C(InitializeTriggerBox(m_unk_4))
{
    const glitch::core::vector3df &size = component->m_unk_4;
    m_unk_4.MinEdge = glitch::core::vector3df(size.X * -0.5f, size.Y * -0.5f, 0.0f);
    m_unk_4.MaxEdge = glitch::core::vector3df(size.X * 0.5f, size.Y * 0.5f, size.Z);

    glitch::core::matrix4 transform(glitch::core::matrix4::E_CONSTRUCTOR_2);
    transform.M[12] = object->m_unk_58.X;
    transform.M[13] = object->m_unk_58.Y;
    transform.M[14] = object->m_unk_58.Z;
    transform.definitelyIdentityMatrix = false;

    const float degreesToRadians = 0.017453292519943295f;
    const glitch::core::vector3df rotation(
        object->m_unk_64.X * degreesToRadians,
        object->m_unk_64.Y * degreesToRadians,
        object->m_unk_64.Z * degreesToRadians);
    transform.setRotationRadians(rotation);
    transform.postScale(object->m_scale);
    transform.getInverse(m_unk_1C);
    *reinterpret_cast<void **>(this) = &g_005227d8;
}

bool CTriggerShapeBox::IntersectWith(const Capsule &capsule)
{
    glitch::core::line3df line;
    line.start.X = capsule.m_unk_0 * m_unk_1C.M[0] + capsule.m_unk_4 * m_unk_1C.M[4] + capsule.m_unk_8 * m_unk_1C.M[8] + m_unk_1C.M[12];
    line.start.Y = capsule.m_unk_0 * m_unk_1C.M[1] + capsule.m_unk_4 * m_unk_1C.M[5] + capsule.m_unk_8 * m_unk_1C.M[9] + m_unk_1C.M[13];
    line.start.Z = capsule.m_unk_0 * m_unk_1C.M[2] + capsule.m_unk_4 * m_unk_1C.M[6] + capsule.m_unk_8 * m_unk_1C.M[10] + m_unk_1C.M[14];
    line.end.X = capsule.m_unk_C.X * m_unk_1C.M[0] + capsule.m_unk_C.Y * m_unk_1C.M[4] + capsule.m_unk_C.Z * m_unk_1C.M[8] + m_unk_1C.M[12];
    line.end.Y = capsule.m_unk_C.X * m_unk_1C.M[1] + capsule.m_unk_C.Y * m_unk_1C.M[5] + capsule.m_unk_C.Z * m_unk_1C.M[9] + m_unk_1C.M[13];
    line.end.Z = capsule.m_unk_C.X * m_unk_1C.M[2] + capsule.m_unk_C.Y * m_unk_1C.M[6] + capsule.m_unk_C.Z * m_unk_1C.M[10] + m_unk_1C.M[14];

    float startTime;
    float endTime;
    return m_unk_4.intersectsWithSegment(line, startTime, endTime);
}
