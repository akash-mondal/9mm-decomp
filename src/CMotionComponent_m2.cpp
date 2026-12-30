#include "game/CMotionComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CNavMesh.h"
#include "game/CNavPath.h"
#include "game/CZone.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"

struct CAwarenessComponent {
    float GetMeleeRange();
    char pad_0[0x78];
    CGameObject* m_target; // +0x78
};

struct CSoldierAIComponent {
    int GetMood();
};

struct NPCAnimationComponent {
    void StateAnimStop(int);
    void StateAnimStart(int, float, int);
    const char* GetRightJumpAnim();
    const char* GetLeftJumpAnim();
    int GetAnimnationIdFromName(const char*);
    void GetMotionVector(int, glitch::core::vector3df&);
    void PlayAnimation(const char*, int, bool);
};

void CMotionComponent::StartRunToPositionUsingNavMesh(const glitch::core::vector3df& target, CZone* zone)
{
    if (m_unk_24 == 2 && m_unk_138) {
        return;
    }

    CGameObject* owner = IComponent::m_gameObject;
    if (!owner->m_unk_CC || !owner->m_unk_CC->GetNavMesh()) {
        StartRunToPosition(target);
        return;
    }

    float curX = owner->m_unk_58.X;
    float curY = owner->m_unk_58.Y;
    float curZ = owner->m_unk_58.Z;
    if (target.X <= curX + 1.0f && curX - 1.0f <= target.X &&
        target.Y <= curY + 1.0f && curY - 1.0f <= target.Y &&
        target.Z <= curZ + 1.0f && curZ - 1.0f <= target.Z) {
        if (m_unk_24 != 11 && !owner->IsDead()) {
            m_unk_44 = 0.0f;
            m_unk_24 = 0;
            m_unk_15D = false;
            m_unk_160 = false;
            m_unk_15F = false;
        }
        return;
    }

    if (m_navPath->Set(owner->m_unk_CC, owner->m_unk_58, zone, target, true)) {
        StartRunPath();
        return;
    }

    if (m_unk_24 != 11 && !owner->IsDead()) {
        m_unk_44 = 0.0f;
        m_unk_24 = 0;
        m_unk_15D = false;
        m_unk_160 = false;
        m_unk_15F = false;
    }
}

bool CMotionComponent::StepBackFromMC(const CGameObject* mc)
{
    if (!mc || m_unk_15F) {
        return false;
    }

    CGameObject* owner = IComponent::m_gameObject;
    CAwarenessComponent* awareness = reinterpret_cast<CAwarenessComponent*>(owner->m_awarenessComponent);
    float range = awareness->GetMeleeRange() - 60.0f;
    if (range < 90.0f) {
        range = 90.0f;
    }

    CSoldierAIComponent* ai = reinterpret_cast<CSoldierAIComponent*>(owner->m_unk_F0);
    if (!ai || ai->GetMood() == 5) {
        return false;
    }

    float diffX = owner->m_unk_58.X - mc->m_unk_58.X;
    float diffY = owner->m_unk_58.Y - mc->m_unk_58.Y;
    float diffZ = owner->m_unk_58.Z - mc->m_unk_58.Z;
    if (diffX * diffX + diffY * diffY + diffZ * diffZ >= range * range) {
        return false;
    }

    m_unk_44 = 0.0f;
    m_unk_15F = true;
    m_unk_138 = false;
    m_unk_13C.X = 0.0f;
    m_unk_13C.Y = 0.0f;
    m_unk_13C.Z = 0.0f;

    glitch::core::vector3df backPos = {
        owner->m_unk_58.X - owner->m_unk_A8.X * 260.0f,
        owner->m_unk_58.Y - owner->m_unk_A8.Y * 260.0f,
        owner->m_unk_58.Z - owner->m_unk_A8.Z * 260.0f
    };
    StartRunToPositionUsingNavMesh(backPos, owner->m_unk_CC);
    m_unk_15D = false;
    return true;
}

void CMotionComponent::UpdateIdle(int /*dt*/)
{
    CGameObject* owner = IComponent::m_gameObject;
    if (owner->IsDead()) {
        m_unk_24 = 11;
        return;
    }

    m_unk_19D = false;
    CAwarenessComponent* awareness = reinterpret_cast<CAwarenessComponent*>(owner->m_awarenessComponent);
    CGameObject* target = awareness->m_target;
    if (StepBackFromMC(target)) {
        return;
    }

    if (target) {
        m_gameObject = target;
        m_unk_11C = true;
    }

    if (owner->m_unk_CC->GetNavMesh()) {
        glitch::core::vector3df pos = owner->m_unk_58;
        glitch::core::vector3df closest = owner->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(pos);
        pos.Z = closest.Z;
        owner->SetPosition(pos);
    }

    NPCAnimationComponent* anim = reinterpret_cast<NPCAnimationComponent*>(owner->m_npcAnimationComponent);
    anim->StateAnimStop(300);

    if (m_unk_15E || !owner->m_awarenessComponent || !awareness->m_target) {
        anim->StateAnimStart(0, 1.0f, 300);
        return;
    }

    float diffX = target->m_unk_58.X - owner->m_unk_58.X;
    float diffY = target->m_unk_58.Y - owner->m_unk_58.Y;
    float diffZ = target->m_unk_58.Z - owner->m_unk_58.Z;
    glitch::core::vector2df dir = { __builtin_sqrtf(diffX * diffX + diffY * diffY), diffZ };
    dir.normalize();

    float horizontal = dir.X * 0.5f;
    float vertical = dir.Y * 2.0f;
    float up = vertical > 0.0f ? vertical : 0.0f;
    float down = vertical < 0.0f ? -vertical : 0.0f;

    anim->StateAnimStop(300);
    anim->StateAnimStart(1, up, 300);
    anim->StateAnimStart(2, horizontal, 300);
    anim->StateAnimStart(3, down, 300);
}

void CMotionComponent::StartStrafeRight(int /*unused*/)
{
    m_unk_20 = false;
    CGameObject* owner = IComponent::m_gameObject;
    if (owner->m_unk_CC->GetNavMesh()) {
        m_unk_54.X = owner->m_unk_9C;
        m_unk_54.Y = owner->m_unk_A0;
        m_unk_54.Z = owner->m_unk_A4;
        m_unk_44 = 0.0f;
        m_unk_60 = owner->m_unk_58;
        m_unk_6C = m_unk_160 ? 170.0f : 600.0f;

        glitch::core::vector3df target = { 0.0f, 0.0f, 0.0f };
        glitch::core::vector3df desired = {
            m_unk_60.X + m_unk_6C * m_unk_54.X,
            m_unk_60.Y + m_unk_6C * m_unk_54.Y,
            m_unk_60.Z + m_unk_6C * m_unk_54.Z
        };
        owner->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(desired, target, -1);
        target.Z = 0.0f;

        float diffX = m_unk_60.X - target.X;
        float diffY = m_unk_60.Y - target.Y;
        float distSq = diffX * diffX + diffY * diffY;
        float minDistSq = m_unk_160 ? 400.0f : 90000.0f;
        if (!(distSq - 100.0f > m_unk_6C * m_unk_6C) && !(distSq < minDistSq)) {
            StartRunToPositionUsingNavMesh(target, owner->m_unk_CC);
            m_unk_24 = 4;
            if (static_cast<int>(m_navPath->m_unk_4.size()) <= 3) {
                return;
            }
            if (!owner->IsDead()) {
                m_unk_44 = 0.0f;
                m_unk_24 = 0;
                m_unk_15D = false;
                m_unk_160 = false;
                m_unk_15F = false;
            }
            return;
        }
    }

    m_unk_20 = true;
    if (m_unk_24 != 11 && !owner->IsDead()) {
        m_unk_44 = 0.0f;
        m_unk_24 = 0;
        m_unk_15D = false;
        m_unk_160 = false;
        m_unk_15F = false;
    }
}

void CMotionComponent::JumpRight()
{
    CGameObject* owner = IComponent::m_gameObject;
    int objId = owner->m_unk_54;
    m_unk_20 = false;

    if (owner->m_unk_CC->GetNavMesh() && owner->m_npcAnimationComponent) {
        m_unk_44 = 0.0f;
        m_unk_70.X = owner->m_unk_9C;
        m_unk_70.Y = owner->m_unk_A0;
        m_unk_70.Z = owner->m_unk_A4;
        m_unk_7C = owner->m_unk_58;

        NPCAnimationComponent* anim = reinterpret_cast<NPCAnimationComponent*>(owner->m_npcAnimationComponent);
        glitch::core::vector3df motion = { 0.0f, 0.0f, 0.0f };
        int animId = anim->GetAnimnationIdFromName(anim->GetRightJumpAnim());
        anim->GetMotionVector(animId, motion);
        m_unk_88 = __builtin_sqrtf(motion.X * motion.X + motion.Y * motion.Y + motion.Z * motion.Z);

        glitch::core::vector3df target = {
            m_unk_7C.X + m_unk_88 * m_unk_70.X,
            m_unk_7C.Y + m_unk_88 * m_unk_70.Y,
            m_unk_7C.Z + m_unk_88 * m_unk_70.Z
        };
        glitch::core::vector3df closest = owner->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(target);

        glitch::core::vector3df endPos;
        bool valid;
        if (objId == 0x1c9c) {
            float diffX = m_unk_7C.X - closest.X;
            float diffY = m_unk_7C.Y - closest.Y;
            float diffZ = m_unk_7C.Z - closest.Z;
            valid = !(diffX * diffX + diffY * diffY + diffZ * diffZ < m_unk_88 * m_unk_88);
            endPos = closest;
        } else {
            float diffX = m_unk_7C.X - closest.X;
            float diffY = m_unk_7C.Y - closest.Y;
            float diffZ = m_unk_7C.Z - m_unk_7C.Z;
            float delta = (diffX * diffX + diffY * diffY + diffZ * diffZ) - m_unk_88 * m_unk_88;
            valid = !(delta < -3.0f) && !(delta > 3.0f);
            endPos.X = m_unk_7C.X + m_unk_88 * m_unk_70.X;
            endPos.Y = m_unk_7C.Y + m_unk_88 * m_unk_70.Y;
            endPos.Z = (m_unk_7C.Z + 40.0f) + m_unk_88 * m_unk_70.Z;
        }

        if (valid) {
            glitch::core::vector3df startPos = { m_unk_7C.X, m_unk_7C.Y, m_unk_7C.Z + 40.0f };
            glitch::core::vector3df hitPoint = { 0.0f, 0.0f, 0.0f };
            glitch::core::triangle3df hitTri = {};
            ECollisionTypes colType = static_cast<ECollisionTypes>(0);
            if (!CLevel::GetLevel()->RayCollision(startPos, endPos, hitPoint, hitTri, colType, false, false)) {
                anim->PlayAnimation(anim->GetRightJumpAnim(), 100, false);
                m_unk_9C = 0.0f;
                m_unk_24 = 6;
                return;
            }
        }
    }

    m_unk_20 = true;
    if (m_unk_24 != 11 && !owner->IsDead()) {
        m_unk_44 = 0.0f;
        m_unk_24 = 0;
        m_unk_15D = false;
        m_unk_160 = false;
        m_unk_15F = false;
    }
}

void CMotionComponent::JumpLeft()
{
    CGameObject* owner = IComponent::m_gameObject;
    int objId = owner->m_unk_54;
    m_unk_20 = false;

    if (owner->m_unk_CC->GetNavMesh() && owner->m_npcAnimationComponent) {
        m_unk_44 = 0.0f;
        m_unk_70.X = -owner->m_unk_9C;
        m_unk_70.Y = -owner->m_unk_A0;
        m_unk_70.Z = -owner->m_unk_A4;
        m_unk_7C = owner->m_unk_58;

        NPCAnimationComponent* anim = reinterpret_cast<NPCAnimationComponent*>(owner->m_npcAnimationComponent);
        glitch::core::vector3df motion = { 0.0f, 0.0f, 0.0f };
        int animId = anim->GetAnimnationIdFromName(anim->GetLeftJumpAnim());
        anim->GetMotionVector(animId, motion);
        m_unk_88 = __builtin_sqrtf(motion.X * motion.X + motion.Y * motion.Y + motion.Z * motion.Z);

        glitch::core::vector3df target = {
            m_unk_7C.X + m_unk_88 * m_unk_70.X,
            m_unk_7C.Y + m_unk_88 * m_unk_70.Y,
            m_unk_7C.Z + m_unk_88 * m_unk_70.Z
        };
        glitch::core::vector3df closest = owner->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(target);

        glitch::core::vector3df endPos;
        bool valid;
        if (objId == 0x1c9c) {
            float diffX = m_unk_7C.X - closest.X;
            float diffY = m_unk_7C.Y - closest.Y;
            float diffZ = m_unk_7C.Z - closest.Z;
            valid = !(diffX * diffX + diffY * diffY + diffZ * diffZ < m_unk_88 * m_unk_88);
            endPos = closest;
        } else {
            float diffX = m_unk_7C.X - closest.X;
            float diffY = m_unk_7C.Y - closest.Y;
            float diffZ = m_unk_7C.Z - m_unk_7C.Z;
            float delta = (diffX * diffX + diffY * diffY + diffZ * diffZ) - m_unk_88 * m_unk_88;
            valid = !(delta < -3.0f) && !(delta > 3.0f);
            endPos.X = m_unk_7C.X + m_unk_88 * m_unk_70.X;
            endPos.Y = m_unk_7C.Y + m_unk_88 * m_unk_70.Y;
            endPos.Z = (m_unk_7C.Z + 40.0f) + m_unk_88 * m_unk_70.Z;
        }

        if (valid) {
            glitch::core::vector3df startPos = { m_unk_7C.X, m_unk_7C.Y, m_unk_7C.Z + 40.0f };
            glitch::core::vector3df hitPoint = { 0.0f, 0.0f, 0.0f };
            glitch::core::triangle3df hitTri = {};
            ECollisionTypes colType = static_cast<ECollisionTypes>(0);
            if (!CLevel::GetLevel()->RayCollision(startPos, endPos, hitPoint, hitTri, colType, false, false)) {
                anim->PlayAnimation(anim->GetLeftJumpAnim(), 100, false);
                m_unk_9C = 0.0f;
                m_unk_24 = 5;
                return;
            }
        }
    }

    m_unk_20 = true;
    if (m_unk_24 != 11 && !owner->IsDead()) {
        m_unk_44 = 0.0f;
        m_unk_24 = 0;
        m_unk_15D = false;
        m_unk_160 = false;
        m_unk_15F = false;
    }
}
