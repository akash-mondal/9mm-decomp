#include "game/CTriggerShapeBox.h"
#include "game/CComponentBuiltinBox.h"
#include "game/CGameObject.h"
#include "game/Capsule.h"
#include "glitch/core/line3d.h"

extern void *g_005227d8;

CTriggerShapeBox::CTriggerShapeBox(CGameObject *object, const CComponentBuiltinBox *component)
    : m_unk_0(&g_005227d8),
      m_unk_4{glitch::core::vector3df(-1.0f, -1.0f, -1.0f), glitch::core::vector3df(1.0f, 1.0f, 1.0f)},
      m_unk_1C(glitch::core::matrix4::E_CONSTRUCTOR_2)
{
    const glitch::core::vector3df &size = component->m_unk_4;
    m_unk_4.MinEdge = glitch::core::vector3df(-0.5f * size.X, -0.5f * size.Y, 0.0f);
    m_unk_4.MaxEdge = glitch::core::vector3df(0.5f * size.X, 0.5f * size.Y, size.Z);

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
}

bool CTriggerShapeBox::IntersectWith(const Capsule &capsule)
{
    const glitch::core::matrix4 &matrix = m_unk_1C;
    const float startX = capsule.m_unk_0;
    const float startY = capsule.m_unk_4;
    const float startZ = capsule.m_unk_8;
    const float endX = capsule.m_unk_C.X;
    const float endY = capsule.m_unk_C.Y;
    const float endZ = capsule.m_unk_C.Z;

    glitch::core::line3df line;
    line.start.X = startX * matrix.M[0] + startY * matrix.M[4] + startZ * matrix.M[8] + matrix.M[12];
    line.start.Y = startX * matrix.M[1] + startY * matrix.M[5] + startZ * matrix.M[9] + matrix.M[13];
    line.start.Z = startX * matrix.M[2] + startY * matrix.M[6] + startZ * matrix.M[10] + matrix.M[14];
    line.end.X = endX * matrix.M[0] + endY * matrix.M[4] + endZ * matrix.M[8] + matrix.M[12];
    line.end.Y = endX * matrix.M[1] + endY * matrix.M[5] + endZ * matrix.M[9] + matrix.M[13];
    line.end.Z = endX * matrix.M[2] + endY * matrix.M[6] + endZ * matrix.M[10] + matrix.M[14];

    float startTime;
    float endTime;
    return m_unk_4.intersectsWithSegment(line, startTime, endTime);
}
