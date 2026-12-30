#include "game/CMotionComponent.h"
#include "game/CComponentMotion.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CNavMesh.h"
#include "game/CNavPath.h"
#include "game/CZone.h"
#include "game/NPCAnimationComponent.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"

void CMotionComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_20);
    stream->Write(m_unk_24);
    stream->Write(m_unk_28);
    stream->Write(m_unk_34);
    stream->Write(m_unk_38);
    stream->Write(m_unk_44);
    stream->Write(m_unk_48);
    stream->Write(m_unk_54);
    stream->Write(m_unk_60);
    stream->Write(m_unk_6C);
    stream->Write(m_unk_70);
    stream->Write(m_unk_7C);
    stream->Write(m_unk_88);
    stream->Write(m_unk_90);
    stream->Write(m_unk_9C);
    stream->Write(m_unk_A0);
    stream->Write(m_unk_A4);
    stream->Write(m_unk_A8);
    stream->Write(m_unk_AC);
    stream->Write(m_unk_B0);
    stream->Write(m_unk_B4);
    stream->Write(m_unk_B8);
    stream->Write(m_unk_10C);
    stream->Write(m_unk_110);
    stream->Write(m_unk_11C);
    stream->Write(m_unk_120);
    stream->Write(m_unk_124);
    stream->Write(m_unk_128);
    stream->Write(m_unk_12C);
    stream->Write(m_unk_130);
    stream->Write(m_unk_134);
    stream->Write(m_unk_138);
    stream->Write(m_unk_13C);
    stream->Write(m_unk_148);
    stream->Write(m_unk_14C);
    stream->Write(m_unk_150);
    stream->Write(m_unk_154);
    stream->Write(m_unk_158);
    stream->Write(m_unk_15C);
    stream->Write(m_unk_15D);
    stream->Write(m_unk_15E);
    stream->Write(m_unk_160);
    stream->Write(m_unk_164);
    stream->Write(m_unk_184);
    stream->Write(m_unk_178);
    stream->Write(m_unk_190);
}

CMotionComponent::CMotionComponent(CGameObject *owner)
    : IComponent(owner)
    , m_componentMotion(NULL)
    , m_unk_28(0.0f, 0.0f, 0.0f)
    , m_unk_38(0.0f, 0.0f, 0.0f)
    , m_unk_48(0.0f, 0.0f, 0.0f)
    , m_unk_54(0.0f, 0.0f, 0.0f)
    , m_unk_60(0.0f, 0.0f, 0.0f)
    , m_unk_70(0.0f, 0.0f, 0.0f)
    , m_unk_7C(0.0f, 0.0f, 0.0f)
    , m_unk_90(0.0f, 0.0f, 0.0f)
    , m_unk_A0(0.0f)
    , m_unk_A4(0.0f)
    , m_unk_A8(0.0f)
    , m_unk_AC(0.0f)
    , m_unk_B0(0.0f)
    , m_unk_B4(0.0f)
    , m_unk_B8(0.0f, 0.0f, 0.0f)
    , m_unk_C4(0)
    , m_unk_C8(0)
    , m_unk_CC(0.0f)
    , m_componentListenerArray()
    , m_unk_10C(0)
    , m_unk_110(0)
    , m_unk_114(false)
    , m_unk_115(false)
    , m_unk_118(-1)
    , m_unk_11C(false)
    , m_unk_120(0.0f)
    , m_unk_124(0.0f)
    , m_unk_128(0.0f)
    , m_unk_12C(0.0f)
    , m_unk_130(0.0f)
    , m_unk_134(0.0f)
    , m_unk_138(true)
    , m_unk_13C(0.0f, 0.0f, 0.0f)
    , m_unk_148(0.0f)
    , m_unk_14C(1.0f)
    , m_unk_150(0.0f)
    , m_unk_154(false)
    , m_unk_158(0)
    , m_unk_15C(true)
    , m_unk_15D(false)
    , m_unk_15E(false)
    , m_unk_15F(false)
    , m_unk_168(false)
    , m_unk_169(false)
    , m_unk_16C(0)
    , m_unk_178(0.0f, 0.0f, 0.0f)
    , m_unk_184(0.0f, 0.0f, 0.0f)
    , m_unk_190(0.0f, 0.0f, 0.0f)
    , m_unk_19D(false)
{
    m_navPath = new CNavPath();
    ResetComponent();
}

bool CMotionComponent::SetNextPointOnPath()
{
    glitch::core::vector3df point;
    float distSq;
    do {
        point = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!m_navPath->GetNextPoint(point)) {
            return false;
        }
        m_unk_38 = point;
        float diffX = IComponent::m_gameObject->m_unk_58.X - point.X;
        float diffY = IComponent::m_gameObject->m_unk_58.Y - point.Y;
        float diffZ = IComponent::m_gameObject->m_unk_58.Z - point.Z;
        distSq = diffX * diffX + diffY * diffY + diffZ * diffZ;
    } while (distSq < 121.0f);

    m_unk_28.X = point.X - IComponent::m_gameObject->m_unk_58.X;
    m_unk_28.Y = point.Y - IComponent::m_gameObject->m_unk_58.Y;
    m_unk_28.Z = point.Z - IComponent::m_gameObject->m_unk_58.Z;
    m_unk_34 = __builtin_sqrtf(
        m_unk_28.X * m_unk_28.X +
        m_unk_28.Y * m_unk_28.Y +
        m_unk_28.Z * m_unk_28.Z);

    if (m_unk_138) {
        m_gameObject = CLevel::GetLevel()->GetPlayer();
        m_unk_11C = true;
        m_unk_9C = 140.0f;
    }

    if (m_unk_34 > 0.0f) {
        float invLen = 1.0f / m_unk_34;
        m_unk_28.X *= invLen;
        m_unk_28.Y *= invLen;
        m_unk_28.Z *= invLen;
    }

    return true;
}

void CMotionComponent::JumpForward()
{
    m_unk_20 = false;
    if (!IComponent::m_gameObject->m_unk_CC->GetNavMesh()) {
        m_unk_20 = true;
        if (m_unk_24 != 11 && !IComponent::m_gameObject->IsDead()) {
            m_unk_44 = 0.0f;
            m_unk_24 = 0;
            m_unk_15D = false;
            m_unk_160 = false;
            m_unk_15F = false;
        }
        return;
    }

    m_unk_70 = IComponent::m_gameObject->m_unk_A8;
    m_unk_44 = 0.0f;
    m_unk_7C = IComponent::m_gameObject->m_unk_58;

    if (m_unk_1C >= 0) {
        glitch::core::vector3df motion(0.0f, 0.0f, 0.0f);
        IComponent::m_gameObject->m_npcAnimationComponent->GetMotionVector(m_unk_1C, motion);
        m_unk_88 = __builtin_fabsf(motion.Y);
    } else {
        m_unk_88 = 0.0f;
    }

    glitch::core::vector3df closest(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df target(
        m_unk_7C.X + m_unk_70.X * m_unk_88,
        m_unk_7C.Y + m_unk_70.Y * m_unk_88,
        m_unk_7C.Z + m_unk_70.Z * m_unk_88);
    IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(target, closest, -1);

    float diffX = m_unk_7C.X - closest.X;
    float diffY = m_unk_7C.Y - closest.Y;
    float diffZ = m_unk_7C.Z - closest.Z;
    if (diffX * diffX + diffY * diffY + diffZ * diffZ < m_unk_88 * m_unk_88 - 200.0f) {
        m_unk_20 = true;
        if (m_unk_24 != 11 && !IComponent::m_gameObject->IsDead()) {
            m_unk_44 = 0.0f;
            m_unk_24 = 0;
            m_unk_15D = false;
            m_unk_160 = false;
            m_unk_15F = false;
        }
        return;
    }

    glitch::core::vector3df hitPos(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df hitTri;
    ECollisionTypes colType;
    float dist = __builtin_fabsf(m_unk_88);
    glitch::core::vector3df rayStart(
        m_unk_7C.X,
        m_unk_7C.Y,
        m_unk_7C.Z + 5.0f);
    glitch::core::vector3df rayEnd(
        rayStart.X + m_unk_70.X * dist,
        rayStart.Y + m_unk_70.Y * dist,
        rayStart.Z + m_unk_70.Z * dist);

    if (CLevel::GetLevel()->RayCollision(rayStart, rayEnd, hitPos, hitTri, colType, false, true)) {
        float hdx = m_unk_7C.X - hitPos.X;
        float hdy = m_unk_7C.Y - hitPos.Y;
        float hdz = m_unk_7C.Z - hitPos.Z;
        if (hdx * hdx + hdy * hdy + hdz * hdz < m_unk_88 * m_unk_88 * 0.95f) {
            m_unk_20 = true;
            if (m_unk_24 != 11 && !IComponent::m_gameObject->IsDead()) {
                m_unk_44 = 0.0f;
                m_unk_24 = 0;
                m_unk_15D = false;
                m_unk_160 = false;
                m_unk_15F = false;
            }
            return;
        }
    }

    NPCAnimationComponent *animation = IComponent::m_gameObject->m_npcAnimationComponent;
    if (animation && m_unk_1C >= 0) {
        animation->PlayAnimation(m_unk_1C, 300, false, 1.0f);
        IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 3);
        IComponent::m_gameObject->m_npcAnimationComponent->SetCurrentAnimationSpeed(m_componentMotion->m_unk_3C);
    }
    m_unk_24 = 7;
}
