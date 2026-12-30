#include "game/CTriggerShapeAABB.h"
#include "game/Capsule.h"
#include "glitch/core/line3d.h"
#include "functions.h"
#include "globals.h"

bool CTriggerShapeAABB::IntersectWith(const Capsule &capsule)
{
    glitch::core::line3d<float> a_line3d;
    float amount;
    float amount2;
    a_line3d.start.X = capsule.m_unk_0;
    a_line3d.start.Y = capsule.m_unk_4;
    a_line3d.start.Z = capsule.m_unk_8;
    a_line3d.end.X = capsule.m_unk_C.X;
    a_line3d.end.Y = capsule.m_unk_C.Y;
    a_line3d.end.Z = capsule.m_unk_C.Z;
    return m_unk_4.intersectsWithSegment(a_line3d, *&amount, amount2);
}
