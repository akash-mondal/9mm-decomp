// CMotionComponent.cpp
#include "game/CMotionComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CAnimationComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CComponentMotion.h"
#include "game/CComponentWeapon.h"
#include "game/CCoverPoint.h"
#include "game/CDamage.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CMeleeCombatComponent.h"
#include "game/CMemoryStream.h"
#include "game/CNavMesh.h"
#include "game/CNavPath.h"
#include "game/CSoldierAIComponent.h"
#include "game/CStateAutomatComponent.h"
#include "game/CWayPointObject.h"
#include "game/CWeaponComponent.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/NPCAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/SColor.h"
#include <string.h>

// start, falling, landed
const char *FALL_ANIMS[3][3] = {
    { "gang_fallof_front", "gang_fallof_falling_front", "gang_fallof_landed_front" },
    { "gang_fallof_front_railing", "gang_fallof_falling_front", "gang_fallof_landed_front" },
    { "gang_fallof_front", "gang_fallof_falling_front", "gang_fallof_landed_back" }
};

const char *FALL_SOUNDS[4] = {
    "sfx_npc_body_fall_1", "sfx_npc_body_fall_2", "sfx_npc_body_fall_3", "sfx_npc_body_fall_4"
};

enum MotionState {
    MOTION_IDLE = 0,
    MOTION_WALK = 1,
    MOTION_RUN = 2,
    MOTION_STRAFE_LEFT = 3,
    MOTION_STRAFE_RIGHT = 4,
    MOTION_JUMP_LEFT = 5,
    MOTION_JUMP_RIGHT = 6,
    MOTION_JUMP_FORWARD = 7,
    MOTION_SLIDE = 9,
    MOTION_FREE = 10,
    MOTION_DYING = 11
};

enum FallPhase { FALL_NONE = 0, FALL_START = 1, FALL_DROPPING = 2, FALL_LANDED = 3, FALL_SLIDING = 4 };

enum RotationFlags {
    ROTATE_LOOK_YAW = 0x01,
    ROTATE_LOOK_PITCH = 0x02,
    ROTATE_LOOK_ROLL = 0x04,
    ROTATE_BY_YAW = 0x08,
    ROTATE_BY_PITCH = 0x10,
    ROTATE_BY_ROLL = 0x20
};

FORCE_INLINE bool CMotionComponent::IsRotating() const
{
    return (m_unk_10C & ROTATE_BY_YAW) || (m_unk_10C & ROTATE_BY_PITCH) || (m_unk_10C & ROTATE_BY_ROLL) ||
           (m_unk_10C & ROTATE_LOOK_YAW) || (m_unk_10C & ROTATE_LOOK_PITCH) || (m_unk_10C & ROTATE_LOOK_ROLL);
}

DEFINED_IN_HEADER(CComponentMotion::~CComponentMotion() {})

void CComponentMotion::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    stream->ReadString(m_unk_8);
    m_unk_C = stream->ReadFloat();
    stream->ReadString(m_unk_10);
    m_unk_14 = stream->ReadFloat();
    stream->ReadString(m_unk_18);
    m_unk_1C = stream->ReadFloat();
    stream->ReadString(m_unk_20);
    m_unk_24 = stream->ReadFloat();
    stream->ReadString(m_unk_28);
    m_unk_2C = stream->ReadFloat();
    stream->ReadString(m_unk_30);
    m_unk_34 = stream->ReadFloat();
    stream->ReadString(m_unk_38);
    m_unk_3C = stream->ReadFloat();
}

CComponentMotion::CComponentMotion() throw()
{
}

void CMotionComponent::StartWalkToPositionUsingNavMesh(const glitch::core::vector3df &target, CZone *targetZone)
{
    if (m_unk_24 == MOTION_WALK && m_unk_138)
        return;

    if (!IComponent::m_gameObject->m_unk_CC || !IComponent::m_gameObject->m_unk_CC->GetNavMesh()) {
        StartWalkToPosition(target);
        return;
    }

    if (IComponent::m_gameObject->m_unk_58 == target) {
        StopMotion(false);
        return;
    }

    if (!m_navPath->Set(IComponent::m_gameObject->m_unk_CC, IComponent::m_gameObject->m_unk_58, targetZone, target, true)) {
        StopMotion(false);
        return;
    }
    StartWalkPath();
}

void CMotionComponent::OnEvent(int eventType, const void *data)
{
    switch (eventType) {
    case 3:
        if (m_unk_168) {
            const glitch::core::vector3df *rotation = static_cast<const glitch::core::vector3df *>(data);
            IComponent::m_gameObject->RotateYaw(rotation->Z);
            IComponent::m_gameObject->RotateRoll(rotation->Y);
            IComponent::m_gameObject->RotatePitch(rotation->X);
        }
        break;

    case 2: {
        CMeleeCombatComponent *melee = static_cast<CMeleeCombatComponent *>(IComponent::m_gameObject->GetComponent(9));
        const bool inMeleeCombat = melee && melee->m_unk_14 != 0;

        if (m_unk_24 == MOTION_DYING) {
            m_unk_48 = *static_cast<const glitch::core::vector3df *>(data);
            m_unk_48.rotateXYBy(IComponent::m_gameObject->m_unk_64.Z);
            UpdateMotion();
        } else if (m_unk_24 == MOTION_FREE || !IComponent::m_gameObject->m_unk_EC ||
                   (!reinterpret_cast<CStateAutomatComponent *>(IComponent::m_gameObject->m_unk_EC)->IsAutomatEnabled() &&
                    !inMeleeCombat)) {
            m_unk_48 = *static_cast<const glitch::core::vector3df *>(data);
            m_unk_48.rotateXYBy(IComponent::m_gameObject->m_unk_64.Z);
            glitch::core::vector3df position = IComponent::m_gameObject->m_unk_58 + m_unk_48;
            if (CLevel::GetLevel()->GetPlayerComponent()->IsHeadButtTarget(IComponent::m_gameObject)) {
                glitch::core::vector3df closest = IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(position);
                if ((position - closest).getLengthSQ() > 36.0f)
                    break;
            }
            IComponent::m_gameObject->SetPosition(position);
            break;
        }

        if (m_unk_24 == MOTION_WALK || m_unk_24 == MOTION_RUN || m_unk_24 == 8 || m_unk_24 == MOTION_SLIDE ||
            m_unk_24 == MOTION_STRAFE_LEFT || m_unk_24 == MOTION_STRAFE_RIGHT) {
            m_unk_48 = *static_cast<const glitch::core::vector3df *>(data);
            m_unk_48.rotateXYBy(IComponent::m_gameObject->m_unk_64.Z);
            UpdateMotion();
        } else if (m_unk_24 == MOTION_JUMP_LEFT || m_unk_24 == MOTION_JUMP_RIGHT || m_unk_24 == MOTION_JUMP_FORWARD) {
            m_unk_48 = *static_cast<const glitch::core::vector3df *>(data);
            m_unk_48.rotateXYBy(IComponent::m_gameObject->m_unk_64.Z);
            UpdateMotion();
        }
        break;
    }

    case 7:
        if (IComponent::m_gameObject->m_unk_F0 && IComponent::m_gameObject->m_unk_F0->GetMood() == 4)
            IComponent::m_gameObject->m_npcAnimationComponent->StartHurtAnim(
                IComponent::m_gameObject->m_unk_F0->m_weaponComponent->m_componentWeapon->m_unk_8);
        break;

    case 10:
        StartDying(static_cast<CDamage *>(const_cast<void *>(data)));
        break;

    case 14: {
        struct MoveEvent {
            const char *m_name;
            const int *m_wayPointId;
        };
        const MoveEvent *event = static_cast<const MoveEvent *>(data);
        if (strcmp(event->m_name, "move") == 0) {
            CWayPointObject *wayPoint = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(*event->m_wayPointId);
            if (wayPoint)
                StartRunToPosition(wayPoint->m_unk_C);
        }
        break;
    }
    }
}

void CMotionComponent::StartStrafeLeft(int)
{
    if (!IComponent::m_gameObject->m_unk_CC->GetNavMesh()) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    m_unk_54 = -IComponent::m_gameObject->m_unk_9C;
    m_unk_44 = 0.0f;
    m_unk_60 = IComponent::m_gameObject->m_unk_58;
    m_unk_6C = m_unk_160 ? 170.0f : 600.0f;

    glitch::core::vector3df target(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df desired = m_unk_60 + m_unk_54 * m_unk_6C;
    IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(desired, target, -1);

    target.Z = 0.0f;
    const float distanceSQ = (glitch::core::vector3df(m_unk_60.X, m_unk_60.Y, 0.0f) - target).getLengthSQ();
    if (distanceSQ - 100.0f > m_unk_6C * m_unk_6C || distanceSQ < (m_unk_160 ? 400.0f : 90000.0f)) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    StartRunToPositionUsingNavMesh(target, IComponent::m_gameObject->m_unk_CC);
    m_unk_24 = MOTION_STRAFE_LEFT;
    if (static_cast<int>(m_navPath->m_unk_4.size()) > 3)
        StopMotion(false);
}

void CMotionComponent::StartStrafeRight(int)
{
    m_unk_20 = false;
    if (!IComponent::m_gameObject->m_unk_CC->GetNavMesh()) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    m_unk_54 = IComponent::m_gameObject->m_unk_9C;
    m_unk_44 = 0.0f;
    m_unk_60 = IComponent::m_gameObject->m_unk_58;
    m_unk_6C = m_unk_160 ? 170.0f : 600.0f;

    glitch::core::vector3df target(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df desired = m_unk_60 + m_unk_54 * m_unk_6C;
    IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(desired, target, -1);

    target.Z = 0.0f;
    const float distanceSQ = (glitch::core::vector3df(m_unk_60.X, m_unk_60.Y, 0.0f) - target).getLengthSQ();
    if (distanceSQ - 100.0f > m_unk_6C * m_unk_6C || distanceSQ < (m_unk_160 ? 400.0f : 90000.0f)) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    StartRunToPositionUsingNavMesh(target, IComponent::m_gameObject->m_unk_CC);
    m_unk_24 = MOTION_STRAFE_RIGHT;
    if (static_cast<int>(m_navPath->m_unk_4.size()) > 3)
        StopMotion(false);
}

void CMotionComponent::Update(int dt)
{
    if (m_unk_24 == 0) {
        CStateAutomatComponent* automat =
            IComponent::m_gameObject->m_unk_EC;
        if (automat && automat->IsAutomatEnabled()) {
            UpdateIdle(dt);
        }
    }

    if (!m_unk_115) {
        UpdateRotation(dt);
    }

    CGameObject* owner = IComponent::m_gameObject;
    if (owner->m_unk_C0.X != owner->m_unk_58.X ||
        owner->m_unk_C0.Y != owner->m_unk_58.Y ||
        owner->m_unk_C0.Z != owner->m_unk_58.Z) {
        UpdateDinamicCollision();
    }

    m_unk_164 = dt;
}

void CMotionComponent::UpdateIdle(int)
{
    if (IComponent::m_gameObject->IsDead()) {
        m_unk_24 = MOTION_DYING;
        return;
    }

    m_unk_19D = false;
    CGameObject *target = IComponent::m_gameObject->m_awarenessComponent->m_unk_78;
    if (StepBackFromMC(target))
        return;

    if (target) {
        m_gameObject = target;
        m_unk_11C = true;
    }

    if (IComponent::m_gameObject->m_unk_CC->GetNavMesh()) {
        glitch::core::vector3df position = IComponent::m_gameObject->m_unk_58;
        position.Z = IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(position).Z;
        IComponent::m_gameObject->SetPosition(position);
    }

    IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(300);
    if (m_unk_15E) {
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(0, 1.0f, 300);
    } else if (IComponent::m_gameObject->m_awarenessComponent && IComponent::m_gameObject->m_awarenessComponent->m_unk_78) {
        glitch::core::vector3df offset =
            IComponent::m_gameObject->m_awarenessComponent->m_unk_78->m_unk_58 - IComponent::m_gameObject->m_unk_58;
        glitch::core::vector2df aim(sqrtf(offset.X * offset.X + offset.Y * offset.Y), offset.Z);
        aim.normalize();
        aim.X *= 0.5f;
        aim.Y *= 2.0f;

        const float up = aim.Y > 0.0f ? aim.Y : 0.0f;
        const float middle = aim.X;
        const float down = aim.Y < 0.0f ? -aim.Y : 0.0f;
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(300);
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(1, up, 300);
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(2, middle, 300);
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(3, down, 300);
    } else {
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(0, 1.0f, 300);
    }
}

void CMotionComponent::UpdateMotion()
{
    float height;
    m_unk_154 = false;
    m_unk_15C = true;
    m_unk_19D = false;

    switch (m_unk_24) {
    case MOTION_SLIDE: {
        glitch::core::vector3df position = IComponent::m_gameObject->GetPosition() + m_unk_28 * m_unk_44;
        IComponent::m_gameObject->SetPosition(position);
        m_unk_44 = 0.0f;
        break;
    }

    case MOTION_WALK:
    case MOTION_RUN:
    case 8: {
        if (IComponent::m_gameObject->IsDead())
            break;

        IComponent::m_gameObject->m_npcAnimationComponent->SetMoveSpeed(0.84f);
        CCoverPoint *cover = IComponent::m_gameObject->m_unk_EC->m_coverPoint;
        CGameObject *target = IComponent::m_gameObject->m_awarenessComponent->m_unk_78;
        if (target && m_unk_138) {
            if (m_unk_13C.X != target->GetPosition().X || m_unk_13C.Y != target->GetPosition().Y ||
                m_unk_13C.Z != target->GetPosition().Z) {
                if ((m_unk_13C - target->GetPosition()).getLengthSQ() > 90000.0f) {
                    StopMotion(false);
                    break;
                }
            }
        }
        if (StepBackFromMC(target))
            break;

        const float range = IComponent::m_gameObject->m_unk_EC->m_weaponComponent->m_componentWeapon->m_unk_5C;
        m_unk_154 = target && (IComponent::m_gameObject->GetPosition() - target->GetPosition()).getLengthSQ() > range * range;

        if (m_unk_24 == MOTION_RUN) {
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(300);
            if (m_unk_15D || (m_unk_154 && m_unk_138 && IComponent::m_gameObject->m_unk_EC->CanSprint())) {
                IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(5, 1.0f, 300);
            } else if (!m_unk_15E && HorizontalAim(target)) {
                m_unk_19D = true;
                IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(400);
                IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(6, m_unk_148, 400);
                IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(7, m_unk_14C, 400);
                IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(8, m_unk_150, 400);
            } else {
                m_unk_15C = true;
                IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(200);
                IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(4, 1.0f, 200);
            }
        } else if (m_unk_15D || (m_unk_154 && m_unk_138 && IComponent::m_gameObject->m_unk_EC->CanSprint())) {
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(300);
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(5, 1.0f, 300);
        } else if (m_unk_15E) {
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(400);
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(13, 1.0f, 400);
        } else {
            RunAimedWalkAnimation(target);
        }

        if (!m_unk_138) {
            if (cover) {
                if (m_unk_158 != 0 &&
                    (IComponent::m_gameObject->GetPosition() - cover->m_unk_C).getLengthSQ() <
                        GetForwardJumpLen() * GetForwardJumpLen() + 90000.0f &&
                    static_cast<int>(m_navPath->m_unk_4.size()) - m_navPath->m_unk_10 <= 3) {
                    m_unk_90 = cover->m_unk_C;
                    m_unk_9C = 400.0f;
                    m_unk_10C |= ROTATE_LOOK_YAW;
                } else if (m_unk_158 == 1 || m_unk_158 == 2) {
                    m_unk_90 = IComponent::m_gameObject->GetPosition() + m_unk_28 * m_unk_34;
                    m_unk_9C = 160.0f;
                    m_unk_10C |= ROTATE_LOOK_YAW;
                } else {
                    m_gameObject = target;
                    m_unk_11C = true;
                    m_unk_9C = 140.0f;
                }

                if (m_unk_158 == 0) {
                    RunAimedWalkAnimation(target);
                } else if (m_unk_158 == 1) {
                } else if (m_unk_158 == 2) {
                    IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(200);
                    IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(5, 1.0f, 200);
                }
            } else {
                m_unk_90 = IComponent::m_gameObject->GetPosition() + m_unk_28 * m_unk_34;
                m_unk_9C = 160.0f;
                m_unk_10C |= ROTATE_LOOK_YAW;
            }
        }

        if (m_unk_48.getLength() > m_unk_164 * 40.0f / 30.0f) {
            m_unk_48 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
            break;
        }

        glitch::core::vector3df direction(m_unk_38.X - IComponent::m_gameObject->GetPosition().X,
                                          m_unk_38.Y - IComponent::m_gameObject->GetPosition().Y, 0.0f);
        direction.rotateXYBy(-IComponent::m_gameObject->m_unk_64.Z);
        UpdateMoveIntensity(glitch::core::vector2df(direction.X, direction.Y));

        glitch::core::vector3df position = IComponent::m_gameObject->GetPosition() + m_unk_48;
        position.Z = IComponent::m_gameObject->m_unk_CC->GetNavMesh()
            ? IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(position).Z
            : position.Z;
        m_unk_44 += m_unk_48.getLength();
        IComponent::m_gameObject->SetPosition(position);

        while (m_unk_44 >= m_unk_34) {
            m_unk_44 -= m_unk_34;
            if (m_unk_34 > 50.0f || IComponent::m_gameObject->m_unk_EC->m_wayPointObject ||
                IComponent::m_gameObject->m_unk_EC->m_coverPoint)
                m_unk_169 = false;

            if (SetNextPointOnPath()) {
                if (IComponent::m_gameObject->m_unk_A8.dotProduct(m_unk_28) < 0.4) {
                    if (m_unk_169 && !m_unk_138)
                        StopMotion(false);
                    else
                        m_unk_169 = true;
                }
            } else {
                StopMotion(false);
                for (int i = 0; i < m_componentListenerArray.m_unk_30; i++)
                    m_componentListenerArray.pad_0[i]->OnEvent(4, NULL);
                break;
            }
        }
        break;
    }

    case MOTION_STRAFE_LEFT:
    case MOTION_STRAFE_RIGHT: {
        if (IComponent::m_gameObject->IsDead())
            break;

        if (m_unk_48.getLength() > m_unk_164 * 40.0f / 30.0f) {
            m_unk_48 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
            break;
        }

        glitch::core::vector3df direction(m_unk_38.X - IComponent::m_gameObject->GetPosition().X,
                                          m_unk_38.Y - IComponent::m_gameObject->GetPosition().Y, 0.0f);
        direction.rotateXYBy(-IComponent::m_gameObject->m_unk_64.Z);
        UpdateMoveIntensity(glitch::core::vector2df(direction.X, direction.Y));

        CGameObject *target = IComponent::m_gameObject->m_awarenessComponent->m_unk_78;
        if (StepBackFromMC(target))
            break;

        if (m_unk_160) {
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(300);
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(11, 1.0f, 300);
        } else if (HorizontalAim(target)) {
            m_unk_19D = true;
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(400);
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(6, m_unk_148, 400);
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(7, m_unk_14C, 400);
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(8, m_unk_150, 400);
        } else {
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(200);
            IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(9, 1.0f, 200);
        }

        glitch::core::vector3df position = IComponent::m_gameObject->GetPosition() + m_unk_48;
        position.Z = IComponent::m_gameObject->m_unk_CC->GetNavMesh()
            ? IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(position).Z
            : position.Z;
        m_unk_44 += m_unk_48.getLength();
        if (m_unk_44 <= 0.0f)
            break;
        IComponent::m_gameObject->SetPosition(position);

        while (m_unk_44 >= m_unk_34) {
            m_unk_44 -= m_unk_34;
            if (!SetNextPointOnPath()) {
                StopMotion(false);
                for (int i = 0; i < m_componentListenerArray.m_unk_30; i++)
                    m_componentListenerArray.pad_0[i]->OnEvent(4, NULL);
                break;
            }
        }
        break;
    }

    case MOTION_JUMP_LEFT:
    case MOTION_JUMP_RIGHT:
    case MOTION_JUMP_FORWARD: {
        glitch::core::vector3df position = IComponent::m_gameObject->GetPosition() + m_unk_48;
        position.Z = IComponent::m_gameObject->m_unk_CC->GetNavMesh()
            ? IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(position).Z
            : position.Z;
        m_unk_44 += m_unk_48.getLength();
        IComponent::m_gameObject->SetPosition(position);
        if (IComponent::m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished()) {
            StopMotion(false);
            for (int i = 0; i < m_componentListenerArray.m_unk_30; i++)
                m_componentListenerArray.pad_0[i]->OnEvent(4, NULL);
        }
        break;
    }

    case MOTION_DYING: {
        glitch::core::vector3df position = IComponent::m_gameObject->GetPosition() + m_unk_48;

        height = position.Z;
        switch (m_unk_16C) {
        case FALL_NONE: {
            if (IComponent::m_gameObject->m_unk_CC->GetNavMesh())
                position.Z = IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(position).Z;

            const bool explosion = IComponent::m_gameObject->m_unk_F0->m_unk_96;
            glitch::scene::ISceneNode *root = IComponent::m_gameObject->m_npcAnimationComponent->m_unk_178;
            if (!root)
                break;

            glitch::core::vector3df rootPosition = root->getAbsolutePosition();
            glitch::core::vector3df center =
                IComponent::m_gameObject->GetPosition() + (rootPosition - IComponent::m_gameObject->GetPosition()) * 0.5f;
            {
                glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
                glitch::core::triangle3df triangle;
                ECollisionTypes type;
                if (CLevel::GetLevel()->RayCollision(IComponent::m_gameObject->GetPosition() + glitch::core::vector3df(0.0f, 0.0f, 20.0f),
                                                     rootPosition, hit, triangle, type, false, false) &&
                    CLevel::GetLevel()->RayCollision(IComponent::m_gameObject->GetPosition() + glitch::core::vector3df(0.0f, 0.0f, 20.0f),
                                                     IComponent::m_gameObject->GetPosition() + glitch::core::vector3df(0.0f, 0.0f, -450.0f),
                                                     hit, triangle, type, false, false)) {
                    if (explosion) {
                        m_unk_178 = glitch::core::vector3df(-m_unk_48.X, -m_unk_48.Y, 0.0f);
                        m_unk_178.normalize();
                        m_unk_178 *= 1.8f;
                    } else {
                        m_unk_178 = glitch::core::vector3df(IComponent::m_gameObject->GetPosition().X - rootPosition.X,
                                                            IComponent::m_gameObject->GetPosition().Y - rootPosition.Y, 0.0f);
                        m_unk_178.normalize();
                        m_unk_178 *= 0.4f;
                    }
                    m_unk_190 = hit;
                    m_unk_190.Z = 0.0f;
                    m_unk_184 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);

                    position = IComponent::m_gameObject->GetPosition();
                    if (explosion)
                        position.Z = hit.Z;

                    m_unk_170 = (m_unk_190 - position).dotProduct(IComponent::m_gameObject->m_unk_A8) > 0.0f ? 0 : 2;
                    IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, explosion ? 4 : 3);
                    m_gameObject = NULL;
                    m_unk_11C = false;
                    m_unk_9C = 0.0f;
                    IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(FALL_ANIMS[m_unk_170][2], explosion ? 50 : 440,
                                                                                     false);

                    glitch::scene::ISceneNode *shadow = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("shadow-node");
                    if (shadow)
                        shadow->setVisible(false);
                    const int sound = random(4);
                    VoxSoundManager::GetInstance()->Play(FALL_SOUNDS[sound], IComponent::m_gameObject->GetPosition(), 0, false);
                    m_unk_16C = FALL_SLIDING;
                }
            }

            m_unk_C4 = rootPosition;
            if (__builtin_fabsf(rootPosition.Z - IComponent::m_gameObject->GetPosition().Z) < 150.0f) {
                glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
                glitch::core::triangle3df triangle;
                ECollisionTypes type;
                if (CLevel::GetLevel()->RayCollision(center, center + glitch::core::vector3df(0.0f, 0.0f, -200.0f), hit, triangle, type,
                                                     false, true)) {
                    if (type != 0)
                        break;
                }
                if (CLevel::GetLevel()->RayCollision(center, center + glitch::core::vector3df(0.0f, 0.0f, -9000.0f), hit, triangle, type,
                                                     false, true)) {
                    m_unk_174 = hit.Z;
                    position.Z = height;
                    m_unk_170 = 0;
                    IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 7);
                    m_gameObject = NULL;
                    m_unk_11C = false;
                    m_unk_9C = 0.0f;
                    m_unk_170 = 0;
                    IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(FALL_ANIMS[m_unk_170][1], 500, true);
                    glitch::scene::ISceneNode *shadow = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("shadow-node");
                    if (shadow)
                        shadow->setVisible(false);
                    m_unk_16C = FALL_DROPPING;
                }
            }
            break;
        }

        case FALL_START:
            if (IComponent::m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished()) {
                glitch::core::vector3df origin = IComponent::m_gameObject->GetPosition();
                glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
                glitch::core::triangle3df triangle;
                ECollisionTypes type;
                if (CLevel::GetLevel()->RayCollision(origin, origin + glitch::core::vector3df(0.0f, 0.0f, -9000.0f), hit, triangle, type,
                                                     false, true))
                    m_unk_174 = hit.Z;
                else
                    m_unk_174 = origin.Z;
                IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(FALL_ANIMS[m_unk_170][1], 330, true);
                m_unk_16C = FALL_DROPPING;
            }
            break;

        case FALL_DROPPING:
            if (m_unk_174 > height) {
                position.Z = m_unk_174;
                IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(FALL_ANIMS[m_unk_170][2], m_unk_170 == 2 ? 80 : 30,
                                                                                 false);
                m_unk_16C = FALL_LANDED;
                const int sound = random(4);
                VoxSoundManager::GetInstance()->Play(FALL_SOUNDS[sound], IComponent::m_gameObject->GetPosition(), 0, false);
            }
            break;

        case FALL_SLIDING: {
            if ((glitch::core::vector3df(position.X, position.Y, 0.0f) - m_unk_190).getLengthSQ() < 3025.0f) {
                m_unk_184 += m_unk_178 * static_cast<float>(m_unk_164);
                position += m_unk_184;
            }
            if (IComponent::m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished())
                break;

            glitch::core::vector3df rootPosition = IComponent::m_gameObject->m_npcAnimationComponent->m_unk_178->getAbsolutePosition();
            glitch::core::vector3df center =
                IComponent::m_gameObject->GetPosition() + (rootPosition - IComponent::m_gameObject->GetPosition()) * 0.5f;
            if (__builtin_fabsf(rootPosition.Z - IComponent::m_gameObject->GetPosition().Z) < 150.0f) {
                glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
                glitch::core::triangle3df triangle;
                ECollisionTypes type;
                if (CLevel::GetLevel()->RayCollision(center, center + glitch::core::vector3df(0.0f, 0.0f, -200.0f), hit, triangle, type,
                                                     false, true)) {
                    if (type != 0)
                        break;
                }
                if (CLevel::GetLevel()->RayCollision(center, center + glitch::core::vector3df(0.0f, 0.0f, -9000.0f), hit, triangle, type,
                                                     false, true)) {
                    m_unk_174 = hit.Z;
                    position.Z = height;
                    m_unk_170 = 0;
                    IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 7);
                    m_gameObject = NULL;
                    m_unk_11C = false;
                    m_unk_9C = 0.0f;
                    m_unk_170 = 0;
                    IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(FALL_ANIMS[m_unk_170][1], 500, true);
                    glitch::scene::ISceneNode *shadow = IComponent::m_gameObject->GetSceneNode()->getSceneNodeFromUID("shadow-node");
                    if (shadow)
                        shadow->setVisible(false);
                    m_unk_16C = FALL_DROPPING;
                }
            }
            break;
        }
        }

        IComponent::m_gameObject->SetPosition(position);
        break;
    }
    }
}

bool CMotionComponent::StepBackFromMC(const CGameObject *player)
{
    if (player && !m_unk_15F) {
        float distance = IComponent::m_gameObject->m_awarenessComponent->GetMeleeRange() - 60.0f;
        distance = distance < 90.0f ? 90.0f : distance;
        if (IComponent::m_gameObject->m_unk_F0 && IComponent::m_gameObject->m_unk_F0->GetMood() != 5) {
            if (IComponent::m_gameObject->m_unk_58.getDistanceFromSQ(player->m_unk_58) < distance * distance) {
                m_unk_44 = 0.0f;
                m_unk_15F = true;
                m_unk_138 = false;
                m_unk_13C = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
                StartRunToPositionUsingNavMesh(IComponent::m_gameObject->m_unk_58 - IComponent::m_gameObject->m_unk_A8 * 260.0f,
                                               IComponent::m_gameObject->m_unk_CC);
                m_unk_15D = false;
                return true;
            }
        }
    }
    return false;
}

void CMotionComponent::StartRunToPositionUsingNavMesh(const glitch::core::vector3df &target, CZone *targetZone)
{
    if (m_unk_24 == MOTION_RUN && m_unk_138)
        return;

    if (!IComponent::m_gameObject->m_unk_CC || !IComponent::m_gameObject->m_unk_CC->GetNavMesh()) {
        StartRunToPosition(target);
        return;
    }

    if (IComponent::m_gameObject->m_unk_58.equals(target, 1.0f)) {
        StopMotion(false);
        return;
    }

    if (!m_navPath->Set(IComponent::m_gameObject->m_unk_CC, IComponent::m_gameObject->m_unk_58, targetZone, target, true)) {
        StopMotion(false);
        return;
    }
    StartRunPath();
}

void CMotionComponent::StartRunToPosition(
    const glitch::core::vector3df& target)
{
    if (IComponent::m_gameObject->m_unk_58.X == target.X &&
        IComponent::m_gameObject->m_unk_58.Y == target.Y &&
        IComponent::m_gameObject->m_unk_58.Z == target.Z) {
        if (m_unk_24 != 11 && !IComponent::m_gameObject->IsDead()) {
            m_unk_44 = 0.0f;
            m_unk_24 = 0;
            m_unk_15D = false;
            m_unk_160 = false;
            m_unk_15F = false;
        }
        return;
    }

    m_navPath->ClearPath();
    m_navPath->AddPoint(IComponent::m_gameObject->m_unk_58);
    m_navPath->AddPoint(target);
    StartRunPath();
}

static inline void StopMotionBody(CMotionComponent *self)
{
    if (self->m_unk_24 != 11 && !self->IComponent::m_gameObject->IsDead()) {
        self->m_unk_44 = 0.0f;
        self->m_unk_24 = 0;
        self->m_unk_15D = false;
        self->m_unk_160 = false;
        self->m_unk_15F = false;
    }
}

void CMotionComponent::JumpLeft()
{
    const int objectId = IComponent::m_gameObject->m_unk_54;
    m_unk_20 = false;
    if (!IComponent::m_gameObject->m_unk_CC->GetNavMesh() || !IComponent::m_gameObject->m_npcAnimationComponent) {
        m_unk_20 = true;
        StopMotionBody(this);
        return;
    }

    float closestX, closestY, closestZ;
    m_unk_44 = 0.0f;
    m_unk_70 = -IComponent::m_gameObject->m_unk_9C;
    m_unk_7C = IComponent::m_gameObject->m_unk_58;

    glitch::core::vector3df motion(0.0f, 0.0f, 0.0f);
    IComponent::m_gameObject->m_npcAnimationComponent->GetMotionVector(
        IComponent::m_gameObject->m_npcAnimationComponent->GetAnimnationIdFromName(
            IComponent::m_gameObject->m_npcAnimationComponent->GetLeftJumpAnim()),
        motion);
    m_unk_88 = motion.getLength();

    glitch::core::vector3df target = m_unk_7C + m_unk_70 * m_unk_88;
    const glitch::core::vector3df closest = IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(target);
    closestX = closest.X;
    closestY = closest.Y;
    closestZ = closest.Z;

    const float z = m_unk_7C.Z;
    if (objectId != 7324) {
        const float difference =
            (m_unk_7C - glitch::core::vector3df(closestX, closestY, z)).getLengthSQ() - m_unk_88 * m_unk_88;
        if (__builtin_fabsf(difference) > 3.0f) {
            m_unk_20 = true;
            StopMotionBody(this);
            return;
        }
    } else if ((m_unk_7C - glitch::core::vector3df(closestX, closestY, closestZ)).getLengthSQ() < m_unk_88 * m_unk_88) {
        m_unk_20 = true;
        StopMotionBody(this);
        return;
    }

    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    ECollisionTypes type;
    glitch::core::vector3df end;
    if (objectId != 7324)
        end = m_unk_7C + glitch::core::vector3df(0.0f, 0.0f, 40.0f) + m_unk_70 * m_unk_88;
    else
        end = glitch::core::vector3df(closestX, closestY, closestZ);
    if (CLevel::GetLevel()->RayCollision(m_unk_7C + glitch::core::vector3df(0.0f, 0.0f, 40.0f), end, hit, triangle, type, false, false)) {
        m_unk_20 = true;
        StopMotionBody(this);
        return;
    }

    IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(
        IComponent::m_gameObject->m_npcAnimationComponent->GetLeftJumpAnim(), 100, false);
    m_unk_9C = 0.0f;
    m_unk_24 = MOTION_JUMP_LEFT;
}

void CMotionComponent::JumpRight()
{
    const int objectId = IComponent::m_gameObject->m_unk_54;
    m_unk_20 = false;
    if (!IComponent::m_gameObject->m_unk_CC->GetNavMesh() || !IComponent::m_gameObject->m_npcAnimationComponent) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    float closestX, closestY, closestZ;
    m_unk_44 = 0.0f;
    m_unk_70 = IComponent::m_gameObject->m_unk_9C;
    m_unk_7C = IComponent::m_gameObject->m_unk_58;

    glitch::core::vector3df motion(0.0f, 0.0f, 0.0f);
    IComponent::m_gameObject->m_npcAnimationComponent->GetMotionVector(
        IComponent::m_gameObject->m_npcAnimationComponent->GetAnimnationIdFromName(
            IComponent::m_gameObject->m_npcAnimationComponent->GetRightJumpAnim()),
        motion);
    m_unk_88 = motion.getLength();

    glitch::core::vector3df target = m_unk_7C + m_unk_70 * m_unk_88;
    const glitch::core::vector3df closest = IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(target);
    closestX = closest.X;
    closestY = closest.Y;
    closestZ = closest.Z;

    const float curZ = m_unk_7C.Z;
    if (objectId != 7324) {
        const float difference =
            (m_unk_7C - glitch::core::vector3df(closestX, closestY, curZ)).getLengthSQ() - m_unk_88 * m_unk_88;
        if ((difference < 0.0f ? -difference : difference) > 3.0f) {
            m_unk_20 = true;
            StopMotion(false);
            return;
        }
    } else if ((m_unk_7C - glitch::core::vector3df(closestX, closestY, closestZ)).getLengthSQ() < m_unk_88 * m_unk_88) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    ECollisionTypes type;
    if (CLevel::GetLevel()->RayCollision(glitch::core::vector3df(0.0f, 0.0f, 40.0f) + m_unk_7C, objectId != 7324 ? m_unk_7C + glitch::core::vector3df(0.0f, 0.0f, 40.0f) + m_unk_70 * m_unk_88 : glitch::core::vector3df(closestX, closestY, closestZ), hit, triangle, type, false, false)) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(
        IComponent::m_gameObject->m_npcAnimationComponent->GetRightJumpAnim(), 100, false);
    m_unk_9C = 0.0f;
    m_unk_24 = MOTION_JUMP_RIGHT;
}

void CMotionComponent::JumpForward()
{
    m_unk_20 = false;
    if (!IComponent::m_gameObject->m_unk_CC->GetNavMesh()) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    m_unk_70 = IComponent::m_gameObject->m_unk_A8;
    m_unk_44 = 0.0f;
    m_unk_7C = IComponent::m_gameObject->m_unk_58;
    GetForwardJumpLen();

    glitch::core::vector3df closest(0.0f, 0.0f, 0.0f);
    glitch::core::vector3df target = m_unk_7C + m_unk_70 * m_unk_88;
    IComponent::m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(target, closest, -1);
    if ((m_unk_7C - closest).getLengthSQ() < m_unk_88 * m_unk_88 - 200.0f) {
        m_unk_20 = true;
        StopMotion(false);
        return;
    }

    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    ECollisionTypes type;
    if (CLevel::GetLevel()->RayCollision(
            m_unk_7C + glitch::core::vector3df(0.0f, 0.0f, 5.0f),
            m_unk_7C + glitch::core::vector3df(0.0f, 0.0f, 5.0f) + m_unk_70 * (m_unk_88 < 0.0f ? -m_unk_88 : m_unk_88), hit,
            triangle, type, false, true)) {
        if ((m_unk_7C - hit).getLengthSQ() < m_unk_88 * m_unk_88 * 0.95f) {
            m_unk_20 = true;
            StopMotion(false);
            return;
        }
    }

    if (IComponent::m_gameObject->m_npcAnimationComponent && m_unk_1C >= 0) {
        IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(m_unk_1C, 300, false, 1.0f);
        IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 3);
        IComponent::m_gameObject->m_npcAnimationComponent->SetCurrentAnimationSpeed(m_componentMotion->m_unk_3C);
    }
    m_unk_24 = MOTION_JUMP_FORWARD;
}

void CMotionComponent::StartWalkToPosition(
    const glitch::core::vector3df& target)
{
    if (IComponent::m_gameObject->m_unk_58.X == target.X &&
        IComponent::m_gameObject->m_unk_58.Y == target.Y &&
        IComponent::m_gameObject->m_unk_58.Z == target.Z) {
        if (m_unk_24 != 11 && !IComponent::m_gameObject->IsDead()) {
            m_unk_44 = 0.0f;
            m_unk_24 = 0;
            m_unk_15D = false;
            m_unk_160 = false;
            m_unk_15F = false;
        }
        return;
    }

    m_navPath->ClearPath();
    m_navPath->AddPoint(IComponent::m_gameObject->m_unk_58);
    m_navPath->AddPoint(target);
    StartWalkPath();
}

void CMotionComponent::StartDying(CDamage *damage)
{
    m_unk_24 = MOTION_DYING;
    m_unk_C4 = IComponent::m_gameObject->m_npcAnimationComponent->m_unk_178->getAbsolutePosition();
    if (damage && damage->m_unk_4 == 13) {
        StartExplosionDeath(damage->m_unk_10);
        return;
    }

    if (IComponent::m_gameObject->m_unk_F0->CanFall()) {
        glitch::core::vector3df start = IComponent::m_gameObject->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, 120.0f);
        glitch::core::vector3df end = start + IComponent::m_gameObject->m_unk_A8 * 300.0f;
        glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
        glitch::core::triangle3df triangle;
        ECollisionTypes type;
        const bool blocked = CLevel::GetLevel()->RayCollision(start, end, hit, triangle, type, false, true);
        if (blocked && type != 0 && !CLevel::GetLevel()->m_unk_5B) {
            IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 3);
            return;
        }
        if (!blocked && !CLevel::GetLevel()->m_unk_5B)
            m_unk_170 = 0;
        else
            m_unk_170 = 1;

        if (CLevel::GetLevel()->m_unk_6C == "ld_mission.lvc")
            m_unk_170 = 1;

        if (!CLevel::GetLevel()->RayCollision(end, end + glitch::core::vector3df(0.0f, 0.0f, -300.0f), hit, triangle, type, false,
                                              true)) {
            m_unk_16C = FALL_START;
            IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 7);
            IComponent::m_gameObject->m_npcAnimationComponent->PlayAnimation(FALL_ANIMS[m_unk_170][0], 300, false);
            m_gameObject = NULL;
            m_unk_11C = false;
            m_unk_9C = 0.0f;
            return;
        }
    }
    IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 3);
}

void CMotionComponent::StartExplosionDeath(const glitch::core::vector3df &source)
{
    const glitch::core::vector3df position = IComponent::m_gameObject->m_unk_58;
    glitch::core::vector3df direction = position - source;
    m_gameObject = NULL;
    m_unk_11C = false;
    m_unk_90 = position + direction;
    m_unk_9C = 2000.0f;
    m_unk_10C |= ROTATE_LOOK_YAW;
    IComponent::m_gameObject->m_unk_F0->m_unk_96 = true;
}

void CMotionComponent::LookAtYaw(CGameObject* target, float yaw)
{
    if (yaw == 0.0f) {
        CGameObject* owner = IComponent::m_gameObject;
        glitch::core::vector3df direction = {
            target->m_unk_58.X - owner->m_unk_58.X,
            target->m_unk_58.Y - owner->m_unk_58.Y,
            target->m_unk_58.Z - owner->m_unk_58.Z
        };
        LookInDirection(direction);
    } else {
        m_gameObject = target;
        m_unk_9C = yaw;
        m_unk_10C |= 1;
    }
}

void CMotionComponent::LookAtRoll(CGameObject* target, float roll)
{
    if (roll == 0.0f) {
        CGameObject* owner = IComponent::m_gameObject;
        glitch::core::vector3df direction = {
            target->m_unk_58.X - owner->m_unk_58.X,
            target->m_unk_58.Y - owner->m_unk_58.Y,
            target->m_unk_58.Z - owner->m_unk_58.Z
        };
        LookInDirection(direction);
    } else {
        m_gameObject = target;
        m_unk_9C = roll;
        m_unk_10C |= 4;
    }
}

void CMotionComponent::LookAtPitch(CGameObject* target, float pitch)
{
    if (pitch == 0.0f) {
        CGameObject* owner = IComponent::m_gameObject;
        glitch::core::vector3df direction = {
            target->m_unk_58.X - owner->m_unk_58.X,
            target->m_unk_58.Y - owner->m_unk_58.Y,
            target->m_unk_58.Z - owner->m_unk_58.Z
        };
        LookInDirection(direction);
    } else {
        m_gameObject = target;
        m_unk_9C = pitch;
        m_unk_10C |= 2;
    }
}

void CMotionComponent::LookAtYaw(const glitch::core::vector3df& target,
                                 float yaw)
{
    if (yaw == 0.0f) {
        CGameObject* owner = IComponent::m_gameObject;
        glitch::core::vector3df direction = {
            target.X - owner->m_unk_58.X,
            target.Y - owner->m_unk_58.Y,
            target.Z - owner->m_unk_58.Z
        };
        LookInDirection(direction);
    } else {
        m_unk_90 = target;
        m_unk_9C = yaw;
        m_unk_10C |= 1;
    }
}

void CMotionComponent::StartWalkPath()
{
    CGameObject* owner = IComponent::m_gameObject;
    if (owner->IsDead()) {
        return;
    }
    m_unk_44 = 0.0f;
    if (m_navPath->m_unk_4.end() - m_navPath->m_unk_4.begin() <= 1) {
        return;
    }
    m_unk_24 = 1;
    m_unk_169 = false;
    SetNextPointOnPath();
}

void CMotionComponent::StartRunPath()
{
    if (IComponent::m_gameObject->IsDead()) {
        return;
    }

    m_unk_44 = 0.0f;
    int byteDiff =
        reinterpret_cast<int>(m_navPath->m_unk_4.end().base()) -
        reinterpret_cast<int>(m_navPath->m_unk_4.begin().base());
    int pathCount = static_cast<int>(
        static_cast<unsigned int>(byteDiff >> 2) * 0xaaaaaaabu);
    if (pathCount <= 1) {
        return;
    }

    m_unk_24 = 2;
    SetNextPointOnPath();
    if (IComponent::m_gameObject->m_npcAnimationComponent) {
        glitch::core::vector2df intensity(0.0f, 1.0f);
        UpdateMoveIntensity(intensity);
    }
    m_unk_169 = false;
}

bool CMotionComponent::SetNextPointOnPath()
{
    glitch::core::vector3df point;
    glitch::core::vector3df position;
    do {
        point = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
        if (!m_navPath->GetNextPoint(point))
            return false;
        m_unk_38 = point;
        position.Z = IComponent::m_gameObject->m_unk_58.Z;
        position.Y = IComponent::m_gameObject->m_unk_58.Y;
        position.X = IComponent::m_gameObject->m_unk_58.X;
    } while ((position - point).getLengthSQ() < 121.0f);

    m_unk_28 = point - position;
    m_unk_34 = m_unk_28.getLength();
    if (m_unk_138) {
        m_gameObject = CLevel::GetLevel()->GetPlayer();
        m_unk_11C = true;
        m_unk_9C = 140.0f;
    }
    if (m_unk_34 > 0.0f)
        m_unk_28 /= m_unk_34;
    return true;
}

void CMotionComponent::RunAimedWalkAnimation(CGameObject *target)
{
    IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStop(400);

    if (target) {
        float deltaZ = target->m_unk_58.Z -
            IComponent::m_gameObject->m_unk_58.Z;
        float deltaY = target->m_unk_58.Y -
            IComponent::m_gameObject->m_unk_58.Y;
        float deltaX = target->m_unk_58.X -
            IComponent::m_gameObject->m_unk_58.X;
        glitch::core::vector2df direction = {
            sqrtf(deltaX * deltaX + deltaY * deltaY),
            deltaZ
        };
        direction.normalize();

        float up = direction.Y > 0.0f ? direction.Y : 0.0f;
        float horizontal = direction.X;
        float down = direction.Y < 0.0f ? -direction.Y : 0.0f;
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            10, up, 400);
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            11, horizontal, 400);
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            12, down, 400);
    } else {
        IComponent::m_gameObject->m_npcAnimationComponent->StateAnimStart(
            13, 1.0f, 400);
    }
}

void CMotionComponent::UpdateMoveIntensity(glitch::core::vector2df direction)
{
    if (direction.X != 0.0f || direction.Y != 0.0f) {
        direction.normalize();
        if (direction.Y >= 0.0f) {
            m_unk_130 = direction.Y;
            m_unk_134 = 0.0f;
            m_unk_120 = direction.X < 0.0f ? -direction.X : 0.0f;
            m_unk_124 = direction.X >= 0.0f ? direction.X : 0.0f;
            m_unk_128 = 0.0f;
            m_unk_12C = 0.0f;
        } else {
            m_unk_130 = 0.0f;
            m_unk_134 = -direction.Y;
            m_unk_120 = 0.0f;
            m_unk_124 = 0.0f;
            m_unk_128 = direction.X < 0.0f ? -direction.X : 0.0f;
            m_unk_12C = 0.0f <= direction.X ? direction.X : 0.0f;
        }
    } else {
        m_unk_130 = 0.0f;
        m_unk_134 = 0.0f;
        m_unk_120 = 0.0f;
        m_unk_124 = 0.0f;
        m_unk_128 = 0.0f;
        m_unk_12C = 0.0f;
    }
}

bool CMotionComponent::HorizontalAim(CGameObject *target)
{
    if (target) {
        glitch::core::vector2df direction(target->m_unk_58.X - IComponent::m_gameObject->m_unk_58.X,
                                          target->m_unk_58.Y - IComponent::m_gameObject->m_unk_58.Y);
        glitch::core::vector2df look(IComponent::m_gameObject->m_unk_A8.X, IComponent::m_gameObject->m_unk_A8.Y);
        direction.normalize();
        const float alignment = look.X * direction.X + look.Y * direction.Y;
        direction.rotateBy(-IComponent::m_gameObject->m_unk_64.Z);
        if (alignment > 0.0f) {
            m_unk_14C = direction.Y;
            if (direction.X > 0.0f) {
                m_unk_150 = direction.X;
                m_unk_148 = 0.0f;
            } else {
                m_unk_148 = -direction.X;
                m_unk_150 = 0.0f;
            }
            m_unk_15C = false;
            return true;
        }
    }
    return false;
}

void CMotionComponent::UpdateRotation(int dt)
{
    if (IComponent::m_gameObject->IsDead() &&
        (!IComponent::m_gameObject->m_unk_F0 || !IComponent::m_gameObject->m_unk_F0->m_unk_96))
        return;
    if (m_unk_9C == 0.0f)
        return;

    if (m_unk_11C) {
        m_gameObject = IComponent::m_gameObject->m_awarenessComponent->m_unk_78;
        m_unk_10C |= ROTATE_LOOK_YAW;
    }

    if ((m_unk_10C & ROTATE_BY_YAW) || (m_unk_10C & ROTATE_BY_PITCH) || (m_unk_10C & ROTATE_BY_ROLL) ||
        (m_unk_10C & ROTATE_LOOK_YAW) || (m_unk_10C & ROTATE_LOOK_PITCH) || (m_unk_10C & ROTATE_LOOK_ROLL))
        m_unk_110 |= 1;
    else
        m_unk_110 &= ~1;

    glitch::core::vector3df target;
    if (m_gameObject)
        target = m_gameObject->m_unk_58;
    else
        target = m_unk_90;

    if (m_unk_10C & ROTATE_BY_YAW) {
        const float step = dt * m_unk_9C / 1000.0f;
        m_unk_AC -= step;
        if (m_unk_AC <= 0.0f) {
            m_unk_10C &= ~ROTATE_BY_YAW;
            m_unk_AC = 0.0f;
            m_unk_A0 = 0.0f;
        } else {
            IComponent::m_gameObject->RotateYaw((m_unk_A0 < 0.0f ? -1.0f : 1.0f) * step);
        }
    }
    if (m_unk_10C & ROTATE_BY_PITCH) {
        const float step = dt * m_unk_9C / 1000.0f;
        m_unk_B0 -= step;
        if (m_unk_B0 <= 0.0f) {
            m_unk_10C &= ~ROTATE_BY_PITCH;
            m_unk_B0 = 0.0f;
            m_unk_A4 = 0.0f;
        } else {
            IComponent::m_gameObject->RotatePitch((m_unk_A4 < 0.0f ? -1.0f : 1.0f) * step);
        }
    }
    if (m_unk_10C & ROTATE_BY_ROLL) {
        const float step = dt * m_unk_9C / 1000.0f;
        m_unk_B4 -= step;
        if (m_unk_B4 <= 0.0f) {
            m_unk_10C &= ~ROTATE_BY_ROLL;
            m_unk_B4 = 0.0f;
            m_unk_A8 = 0.0f;
        } else {
            IComponent::m_gameObject->RotateRoll((m_unk_A8 < 0.0f ? -1.0f : 1.0f) * step);
        }
    }

    if (m_unk_10C & ROTATE_LOOK_YAW) {
        const float step = dt * m_unk_9C / 1000.0f;
        CGameObject *object = IComponent::m_gameObject;
        glitch::core::vector2df direction(target.X - object->m_unk_58.X, target.Y - object->m_unk_58.Y);
        glitch::core::vector2df look(object->m_unk_A8.X, object->m_unk_A8.Y);
        const float angle = static_cast<float>(atan2(direction.Y * look.X - direction.X * look.Y,
                                                     direction.X * look.X + direction.Y * look.Y)) * glitch::core::RADTODEG;
        if (glitch::core::abs_(angle) <= step) {
            object->RotateYaw(angle);
            m_unk_10C &= ~ROTATE_LOOK_YAW;
        } else {
            object->RotateYaw((angle < 0.0f ? -1.0f : 1.0f) * step);
        }
    }
    if (m_unk_10C & ROTATE_LOOK_PITCH) {
        const float step = dt * m_unk_9C / 1000.0f;
        CGameObject *object = IComponent::m_gameObject;
        glitch::core::vector2df direction(target.Z - object->m_unk_58.Z, target.Y - object->m_unk_58.Y);
        glitch::core::vector2df look(object->m_unk_B4.Y, object->m_unk_B4.Z);
        const float angle = static_cast<float>(atan2(direction.Y * look.X - direction.X * look.Y,
                                                     direction.X * look.X + direction.Y * look.Y)) * glitch::core::RADTODEG;
        if (glitch::core::abs_(angle) <= step) {
            object->RotatePitch(angle);
            m_unk_10C &= ~ROTATE_LOOK_PITCH;
        } else {
            object->RotatePitch((angle < 0.0f ? -1.0f : 1.0f) * step);
        }
    }
    if (m_unk_10C & ROTATE_LOOK_ROLL) {
        const float step = dt * m_unk_9C / 1000.0f;
        CGameObject *object = IComponent::m_gameObject;
        glitch::core::vector2df direction(target.Z - object->m_unk_58.Z, target.X - object->m_unk_58.X);
        glitch::core::vector2df look(object->m_unk_9C.Z, object->m_unk_9C.X);
        const float angle = static_cast<float>(atan2(direction.Y * look.X - direction.X * look.Y,
                                                     direction.X * look.X + direction.Y * look.Y)) * glitch::core::RADTODEG;
        if (glitch::core::abs_(angle) <= step) {
            object->RotateRoll(angle);
            m_unk_10C &= ~ROTATE_LOOK_ROLL;
        } else {
            object->RotateRoll((angle < 0.0f ? -1.0f : 1.0f) * step);
        }
    }
}

bool CMotionComponent::IsMotionFinished(void *component)
{
    CMotionComponent *motion = static_cast<CMotionComponent *>(component);
    unsigned char result = 1;
    if (motion) {
        int state = motion->m_unk_24;
        result = state == MOTION_IDLE;
    }
    return result;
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
    , m_unk_C4(0.0f, 0.0f, 0.0f)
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

bool CMotionComponent::IsRotationFinished(void *component)
{
    CMotionComponent *motion = static_cast<CMotionComponent *>(component);
    if (!motion)
        return true;
    const unsigned int flags = motion->m_unk_10C;
    if ((flags & 0x38) != 0 || (*reinterpret_cast<const unsigned char *>(&motion->m_unk_10C) & 1) != 0)
        return false;
    return (flags & 6) == 0;
}

void CMotionComponent::RenderDebug()
{
    static const glitch::video::SColor colors[6] = {
        glitch::video::SColor(0xff, 0xff, 0xff, 0x00),
        glitch::video::SColor(0xff, 0xff, 0x00, 0xff),
        glitch::video::SColor(0xff, 0x00, 0xff, 0xff),
        glitch::video::SColor(0xff, 0xff, 0x00, 0x00),
        glitch::video::SColor(0xff, 0x00, 0xff, 0x00),
        glitch::video::SColor(0xff, 0x00, 0x00, 0xff)
    };
}

void CMotionComponent::ReInit()
{
    if (IComponent::m_gameObject->m_npcAnimationComponent) {
        m_unk_14 = IComponent::m_gameObject->m_npcAnimationComponent->
            GetAnimnationIdFromName(
            m_componentMotion->m_unk_28.c_str());
        m_unk_18 = IComponent::m_gameObject->m_npcAnimationComponent->
            GetAnimnationIdFromName(
            m_componentMotion->m_unk_30.c_str());
        m_unk_1C = IComponent::m_gameObject->m_npcAnimationComponent->
            GetAnimnationIdFromName(
            m_componentMotion->m_unk_38.c_str());
        IComponent::m_gameObject->m_npcAnimationComponent->
            SetMoveIntensities(
            &m_unk_120, &m_unk_124, &m_unk_128,
            &m_unk_12C, &m_unk_130, &m_unk_134);
        IComponent::m_gameObject->m_npcAnimationComponent->m_unk_D4.
            AddComponent(this);
    }

    m_unk_114 = false;
    m_unk_115 = false;
    m_unk_118 = -1;
}

CMotionComponent::~CMotionComponent()
{
    if (m_componentMotion && m_componentMotion != m_unk_8)
        delete m_componentMotion;
    if (m_navPath) {
        delete m_navPath;
        m_navPath = NULL;
    }
}

void CMotionComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentMotion = new CComponentMotion();
        m_componentMotion->Load(stream);
    } else {
        m_componentMotion = static_cast<CComponentMotion *>(m_unk_8);
    }

    if (!m_componentMotion) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 149,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/MotionComponent.cpp");
    }
}

__attribute__((always_inline)) float CMotionComponent::GetForwardJumpLen()
{
    if (0 <= m_unk_1C) {
        glitch::core::vector3df motion = { 0.0f, 0.0f, 0.0f };
        IComponent::m_gameObject->m_npcAnimationComponent->GetMotionVector(
            m_unk_1C, motion);
        m_unk_88 = __builtin_fabsf(motion.Y);
    } else {
        m_unk_88 = 0.0f;
    }
    return m_unk_88;
}

void CMotionComponent::PauseMotion()
{
    if (m_unk_114) {
        return;
    }

    m_unk_114 = true;
    NPCAnimationComponent *animation = static_cast<NPCAnimationComponent *>(
        IComponent::m_gameObject->GetComponent(13));
    if (animation) {
        m_unk_118 = animation->m_unk_19C;
        animation->PlayAnimation("idle", 180, false);
        animation->SetCurrentAnimationLoop(true);
    }
}

void CMotionComponent::PauseRotation()
{
    if (m_unk_115) {
        return;
    }

    m_unk_115 = true;
    NPCAnimationComponent *animation = static_cast<NPCAnimationComponent *>(
        IComponent::m_gameObject->GetComponent(13));
    if (animation) {
        m_unk_118 = animation->m_unk_19C;
        animation->PlayAnimation("idle", 180, false);
        animation->SetCurrentAnimationLoop(true);
    }
}

void CMotionComponent::UnpauseMotion()
{
    if (m_unk_114) {
        m_unk_114 = false;
        CAnimationComponent *animation = static_cast<CAnimationComponent *>(IComponent::m_gameObject->GetComponent(12));
        if (animation) {
            animation->PlayAnimation(m_unk_118, 0);
            animation->SetLoop(true);
            m_unk_118 = -1;
        }
    }
}

void CMotionComponent::UnpauseRotation()
{
    if (m_unk_115) {
        m_unk_115 = false;
        CAnimationComponent *animation = static_cast<CAnimationComponent *>(IComponent::m_gameObject->GetComponent(12));
        if (animation) {
            animation->PlayAnimation(m_unk_118, 0);
            animation->SetLoop(true);
            m_unk_118 = -1;
        }
    }
}

void CMotionComponent::LookInDirection(const glitch::core::vector3df &direction)
{
    float yaw = static_cast<float>(glitch::core::vector2df(direction.X, direction.Y).getAngleTrig());
    yaw -= 90.0f;
    IComponent::m_gameObject->SetRotation(glitch::core::vector3df(0.0f, 0.0f, yaw));
}

void CMotionComponent::Init()
{
    IComponent::m_gameObject->m_componentListenerArray.AddComponent(this);
    if (IComponent::m_gameObject->m_healthComponent) {
        IComponent::m_gameObject->m_healthComponent->m_unk_38.AddComponent(this);
        IComponent::m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);
    }
    ReInit();
}

void CMotionComponent::ResetComponent()
{
    m_unk_24 = MOTION_IDLE;
    m_unk_118 = -1;
    m_gameObject = NULL;
    m_unk_9C = 0.0f;
    m_unk_114 = false;
    m_unk_115 = false;
    m_unk_11C = false;
    m_unk_169 = false;
    m_unk_16C = FALL_NONE;
    m_unk_D0 = false;
    m_unk_184 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    m_unk_178 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    if (IComponent::m_gameObject->m_npcAnimationComponent)
        IComponent::m_gameObject->m_npcAnimationComponent->EnableCurrentAnimationMotionUpdate(true, 3);
}

__attribute__((always_inline)) void CMotionComponent::StopMotion(bool dying)
{
    if (m_unk_24 != MOTION_DYING && !IComponent::m_gameObject->IsDead()) {
        m_unk_44 = 0.0f;
        m_unk_24 = dying ? MOTION_FREE : MOTION_IDLE;
        m_unk_15D = false;
        m_unk_160 = false;
        m_unk_15F = false;
    }
}

void CMotionComponent::UpdateDinamicCollision()
{
    CCollisionComponent *collision = static_cast<CCollisionComponent *>(IComponent::m_gameObject->GetComponent(14));
    if (collision)
        collision->UpdateDinamicCollision();
}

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

void CMotionComponent::SaveLoad(CMemoryStream *stream)
{
    stream->Read(m_unk_20);
    stream->Read(m_unk_24);
    stream->Read(m_unk_28);
    stream->Read(m_unk_34);
    stream->Read(m_unk_38);
    stream->Read(m_unk_44);
    stream->Read(m_unk_48);
    stream->Read(m_unk_54);
    stream->Read(m_unk_60);
    stream->Read(m_unk_6C);
    stream->Read(m_unk_70);
    stream->Read(m_unk_7C);
    stream->Read(m_unk_88);
    stream->Read(m_unk_90);
    stream->Read(m_unk_9C);
    stream->Read(m_unk_A0);
    stream->Read(m_unk_A4);
    stream->Read(m_unk_A8);
    stream->Read(m_unk_AC);
    stream->Read(m_unk_B0);
    stream->Read(m_unk_B4);
    stream->Read(m_unk_B8);
    stream->Read(m_unk_10C);
    stream->Read(m_unk_110);
    stream->Read(m_unk_11C);
    stream->Read(m_unk_120);
    stream->Read(m_unk_124);
    stream->Read(m_unk_128);
    stream->Read(m_unk_12C);
    stream->Read(m_unk_130);
    stream->Read(m_unk_134);
    stream->Read(m_unk_138);
    stream->Read(m_unk_13C);
    stream->Read(m_unk_148);
    stream->Read(m_unk_14C);
    stream->Read(m_unk_150);
    stream->Read(m_unk_154);
    stream->Read(m_unk_158);
    stream->Read(m_unk_15C);
    stream->Read(m_unk_15D);
    stream->Read(m_unk_15E);
    stream->Read(m_unk_160);
    stream->Read(m_unk_164);
    stream->Read(m_unk_184);
    stream->Read(m_unk_178);
    stream->Read(m_unk_190);
}

bool CMotionComponent::IsOneHandAiming()
{
    return m_unk_19D || (IComponent::m_gameObject->m_unk_F0 && IComponent::m_gameObject->m_unk_F0->m_coverPoint);
}

void CMotionComponent::RotateRollByAngle(float angle, float speed)
{
    if (speed != 0.0f && angle != 0.0f) {
        m_unk_9C = speed;
        m_unk_A8 = angle;
        m_unk_B4 = angle < 0.0f ? -angle : angle;
        m_unk_10C |= ROTATE_BY_ROLL;
    }
}

void CMotionComponent::RotatePitchByAngle(float angle, float speed)
{
    if (speed != 0.0f && angle != 0.0f) {
        m_unk_9C = speed;
        m_unk_A4 = angle;
        m_unk_B0 = angle < 0.0f ? -angle : angle;
        m_unk_10C |= ROTATE_BY_PITCH;
    }
}

void CMotionComponent::RotateYawByAngle(float angle, float speed)
{
    if (speed != 0.0f && angle != 0.0f) {
        m_unk_9C = speed;
        m_unk_A0 = angle;
        m_unk_AC = angle < 0.0f ? -angle : angle;
        m_unk_10C |= ROTATE_BY_YAW;
    }
}

void CMotionComponent::ReleaseTarget()
{
    m_gameObject = 0;
    m_unk_11C = 0;
}

void CMotionComponent::LockTarget(CGameObject *gameObject)
{
    m_gameObject = gameObject;
    m_unk_11C = 1;
}

int CMotionComponent::GetType() const
{
    return 0x13;
}
