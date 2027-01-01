#define AI_CONTROLLER_FILE "../../src/Gameplay/Core/Ai/AiController.h"
// CSoldierAIComponent.cpp
#include "game/CSoldierAIComponent.h"
#include "game/Application.h"
#include "game/CAIController.h"
#include "game/CAwarenessComponent.h"
#include "game/CBulletTime.h"
#include "game/CComponentLevelProperties.h"
#include "game/CComponentSoldierAI.h"
#include "game/CComponentWeapon.h"
#include "game/CContainerPrimaryWeapon.h"
#include "game/CContainerRelations.h"
#include "game/CContainerSecondaryWeapon.h"
#include "game/CContainerWeaponVariation.h"
#include "game/CCoverPoint.h"
#include "game/CDamage.h"
#include "game/CDecalComponent.h"
#include "game/CEffectComponent.h"
#include "game/CEnemySoundsComponent.h"
#include "game/CFpsParticleSizeAffector.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CGameSettings.h"
#include "game/CHealthComponent.h"
#include "game/CJumpZoneComponent.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CMotionComponent.h"
#include "game/CNavMesh.h"
#include "game/CWayPointObject.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/Capsule.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/EvGenericParam.h"
#include "game/EvMakeNoise.h"
#include "game/GlobalEventManager.h"
#include "game/IdleState.h"
#include "game/NPCAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "game/TCoverObject.h"
#include "game/TTarget.h"
#include "game/VoxSoundManager.h"
#include "Structs/GameObjectState.h"
#include "Structs/IdleState.h"
#include "Structs/SA_State.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/line3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace {
const int WEAPON_COMPONENT = 0x1e;
const int DECAL_COMPONENT = 0x1f;
const int SOLDIER_AI_COMPONENT = 0x2d;
const int ENEMY_SOUNDS_COMPONENT = 0x2e;
const int EFFECT_COMPONENT = 0x47;
const int DEFAULT_WEAPON = 0x2372;
const int JUMP_ZONE = 20004;
const int JUMP_ZONE_COMPONENT = 0x3c;
}

// data of the events that carry a name and its values
struct NamedEvent {
    const char *name;
    const int *values;
};

static inline void SetLookTarget(CMotionComponent *motion, bool active, glitch::core::vector3df position)
{
    motion->m_unk_138 = active;
    motion->m_unk_13C = position;
}

inline CComponentSoldierAI::CComponentSoldierAI()
{
}

inline void CComponentSoldierAI::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadChar() != '\0';
    m_unk_9 = stream->ReadChar() != '\0';
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadFloat();
    m_unk_14 = stream->ReadInt();
    stream->ReadString(m_unk_18);
    m_unk_1C = stream->ReadInt();
    m_unk_20 = stream->ReadInt();
    stream->ReadString(m_unk_24);
    m_unk_28 = stream->ReadChar() != '\0';
    m_unk_2C = stream->ReadFloat();
    m_unk_30 = stream->ReadFloat();
    m_unk_34 = stream->ReadChar() != '\0';
    m_unk_38 = stream->ReadInt();
    m_unk_3C = stream->ReadInt();

    int count = stream->ReadInt();
    m_unk_40.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_40.push_back(CContainerRelations());
        m_unk_40.back().Load(stream);
    }

    stream->ReadString(m_unk_4C);
    stream->ReadString(m_unk_50);
    m_unk_54 = stream->ReadInt();
    m_unk_58 = stream->ReadInt();
    m_unk_5C = stream->ReadInt();
    m_unk_60 = stream->ReadInt();
    m_unk_64 = stream->ReadInt();
    m_unk_68 = stream->ReadChar() != '\0';
}

inline int CSoldierAIComponent::GetType() const
{
    return SOLDIER_AI_COMPONENT;
}

void CSoldierAIComponent::SA_ProcessScriptInstruction(int instruction, int value)
{
    switch (instruction) {
    case 1:
        m_gameObject->Enable(false);
        if (m_unk_CC) {
            m_unk_CC->ReqInvalidate();
            m_unk_CC = NULL;
        }
        RemoveBleedingEffect();
        break;
    case 10: {
        CGameObject *target = m_gameObject->m_awarenessComponent->m_unk_78;
        if (target)
            Fire(target, value);
        break;
    }
    case 11:
        Fire(NULL, 0);
        break;
    case 13:
        m_gameObject->m_npcAnimationComponent->PlayAnimation("some bite anim", 300, false);
        break;
    case 16:
        m_unk_95 = value != 0;
        break;
    case 17:
        m_gameObject->m_motionComponent->m_unk_15E = value == 0;
        break;
    case 18:
        m_gameObject->m_motionComponent->m_unk_168 = value != 0;
        break;
    case 19:
        m_gameObject->m_npcAnimationComponent->StartHurtAnim(m_weaponComponent->m_componentWeapon->m_unk_8);
        break;
    case 22: {
        CGameObject *target = m_gameObject->m_awarenessComponent->m_unk_78;
        if (target) {
            glitch::core::vector3df targetPosition;
            targetPosition = target->m_unk_58;
            glitch::core::vector3df direction = targetPosition - m_gameObject->m_unk_58;
            const bool isInRange = m_gameObject->m_awarenessComponent->m_unk_55;
            float distance = m_gameObject->m_awarenessComponent->GetMeleeRange();
            if (isInRange) {
                direction.normalize();
            } else {
                distance *= 1.7f;
                direction = target->m_unk_9C;
                if (rand() & 1)
                    direction = -direction;
            }
            if (m_gameObject->GetComponent(9))
                direction = -direction;
            SetLookTarget(m_gameObject->m_motionComponent, true, targetPosition);
            m_gameObject->m_motionComponent->StartWalkToPositionUsingNavMesh(targetPosition - direction * distance, target->m_unk_CC);
            if (target->m_unk_175)
                m_gameObject->m_motionComponent->LockTarget(target);
        }
        LeaveCover();
        break;
    }
    case 23: {
        CGameObject *target = m_gameObject->m_awarenessComponent->m_unk_78;
        if (target) {
            glitch::core::vector3df targetPosition;
            targetPosition = target->m_unk_58;
            glitch::core::vector3df direction = targetPosition - m_gameObject->m_unk_58;
            const bool isInRange = m_gameObject->m_awarenessComponent->m_unk_55;
            float distance = m_gameObject->m_awarenessComponent->GetMeleeRange();
            if (isInRange) {
                direction.normalize();
            } else {
                distance *= 1.7f;
                direction = target->m_unk_9C;
                if (rand() & 1)
                    direction = -direction;
            }
            if (m_gameObject->GetComponent(9)) {
                direction = -direction;
                distance = 5.0f;
            }
            SetLookTarget(m_gameObject->m_motionComponent, true, targetPosition);
            m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(targetPosition - direction * distance, target->m_unk_CC);
            if (target->m_unk_175)
                m_gameObject->m_motionComponent->LockTarget(target);
        }
        LeaveCover();
        break;
    }
    case 24:
        m_unk_94 = true;
        if (value == 2)
            m_gameObject->m_motionComponent->m_unk_160 = true;
        m_gameObject->m_motionComponent->StartStrafeLeft(value);
        LeaveCover();
        break;
    case 25:
        m_unk_94 = true;
        if (value == 2)
            m_gameObject->m_motionComponent->m_unk_160 = true;
        m_gameObject->m_motionComponent->StartStrafeRight(value);
        LeaveCover();
        break;
    case 26:
        m_unk_94 = value != 0;
        break;
    case 27:
        m_unk_90 = 0;
        break;
    case 28:
        if (m_gameObject->m_awarenessComponent->m_unk_78)
            m_gameObject->m_motionComponent->JumpLeft();
        LeaveCover();
        break;
    case 29:
        if (m_gameObject->m_awarenessComponent->m_unk_78)
            m_gameObject->m_motionComponent->JumpRight();
        LeaveCover();
        break;
    case 30:
        if (m_gameObject->m_awarenessComponent->m_unk_78)
            m_gameObject->m_motionComponent->JumpForward();
        break;
    case 20:
        if (m_wayPointObject) {
            SetLookTarget(m_gameObject->m_motionComponent, false, glitch::core::vector3df(0.0f, 0.0f, 0.0f));
            m_gameObject->m_motionComponent->StartWalkToPositionUsingNavMesh(m_wayPointObject->m_unk_C, m_wayPointObject->m_zone);
            LeaveCover();
        }
        break;
    case 21:
        if (m_wayPointObject) {
            SetLookTarget(m_gameObject->m_motionComponent, false, glitch::core::vector3df(0.0f, 0.0f, 0.0f));
            m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(m_wayPointObject->m_unk_C, m_wayPointObject->m_zone);
            m_unk_40 = value == 1;
            m_gameObject->m_motionComponent->m_unk_15D = m_unk_40;
            m_gameObject->m_motionComponent->LookAtYaw(m_wayPointObject->m_unk_C, 360.0f);
            LeaveCover();
        }
        break;
    case 33: {
        CCoverPoint *previousCover = m_coverPoint;
        ChooseCover();
        m_unk_79 = m_coverPoint != previousCover;
        if (m_unk_79) {
            SetLookTarget(m_gameObject->m_motionComponent, false, glitch::core::vector3df(0.0f, 0.0f, 0.0f));
            m_gameObject->m_motionComponent->m_unk_158 = value;
            m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(m_coverPoint->m_unk_C, m_gameObject->m_unk_CC);
            m_gameObject->m_motionComponent->LookAtYaw(m_coverPoint->m_unk_C, 360.0f);
        }
        break;
    }
    case 34:
        LeaveCover();
        break;
    case 35: {
        glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        GetNewPosition(position, value == 2);
        CGameObject *target = m_gameObject->m_awarenessComponent->m_unk_78;
        if (target)
            SetLookTarget(m_gameObject->m_motionComponent, true, target->m_unk_58);
        else
            SetLookTarget(m_gameObject->m_motionComponent, false, glitch::core::vector3df(0.0f, 0.0f, 0.0f));
        if (value == 0 || value == 2)
            m_gameObject->m_motionComponent->StartWalkToPositionUsingNavMesh(position, m_gameObject->m_unk_CC);
        else
            m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(position, m_gameObject->m_unk_CC);
        break;
    }
    case 36:
        m_weaponComponent->SetAmmo(m_weaponComponent->GetClipSize());
        m_gameObject->m_npcAnimationComponent->TorsoAnimStart(NPC_SHOOT_ANIM_NAMES[m_weaponComponent->m_componentWeapon->m_unk_8][2], false, 1.0f, 300);
        break;
    case 37:
        m_gameObject->m_npcAnimationComponent->TorsoAnimStart("mc_weapon_change", false, 1.0f, 300);
        break;
    case 44:
        if (value == 1) {
            m_unk_6C = false;
            m_unk_6E = true;
        } else {
            m_unk_6D = false;
            m_unk_6E = false;
        }
        break;
    case 40:
        m_unk_6F = value == 1;
        break;
    case 41:
        m_unk_7C = 0;
        m_gameObject->m_awarenessComponent->SetCurrentTarget(NULL);
        ScaleRimlightIntensity(m_gameObject->GetSceneNode(), 0.5f);
        break;
    case 14:
        m_unk_84 = value == 1;
        break;
    case 12:
        m_unk_A0 = 0;
        break;
    case 39:
        m_unk_7C = value;
        break;
    case 15:
        if (m_unk_88)
            VoxSoundManager::GetInstance()->Play(m_unk_88, m_gameObject->m_unk_58, 0, false);
        break;
    case 38:
        break;
    default:
        CStateAutomatComponent::SA_ProcessScriptInstruction(instruction, value);
        break;
    }
}

bool CSoldierAIComponent::ChooseCover()
{
    CGameObject *gameObject = m_gameObject;
    CZone *zone = gameObject->m_unk_CC;
    for (std::list<TCoverObject>::iterator it = zone->m_unk_78.begin(); it != zone->m_unk_78.end(); ++it)
        it->m_unk_4 = (it->m_unk_0->m_unk_C - gameObject->m_unk_58).getLengthSQ();
    zone->m_unk_78.sort();

    for (std::list<TCoverObject>::iterator it = zone->m_unk_78.begin(); it != zone->m_unk_78.end(); ++it) {
        if (it->m_unk_0->m_gameObject->m_unk_13C && (!it->m_unk_0->m_unk_0 || it->m_unk_0->m_unk_0 == m_gameObject)) {
            if (it->m_unk_4 > m_componentSoldierAI->m_unk_10 * m_componentSoldierAI->m_unk_10)
                break;
            if (CheckCoverIsSafe(it->m_unk_0) && !CheckCoverIsBehind(it->m_unk_0)) {
                CCoverPoint *coverPoint = it->m_unk_0;
                LeaveCover();
                m_coverPoint = coverPoint;
                coverPoint->m_unk_0 = m_gameObject;
                return true;
            }
        }
    }
    return false;
}

void CSoldierAIComponent::StarRunningToWaypoint(int waypointId)
{
    if (waypointId <= 0) {
        CWayPointObject *waypoint = CLevel::GetLevel()->GetPlayerComponent()->m_wayPointObject;
        if (waypoint) {
            m_wayPointObject = waypoint;
            glitch::core::vector3df waypointPosition;
            waypointPosition = waypoint->m_unk_C;
            glitch::core::vector3df direction = waypointPosition - m_gameObject->m_unk_58;
            direction.normalize();
            SetLookTarget(m_gameObject->m_motionComponent, false, glitch::core::vector3df(0.0f, 0.0f, 0.0f));
            m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(
                waypointPosition - direction * m_gameObject->m_awarenessComponent->GetMeleeRange(), m_wayPointObject->m_zone);
            m_gameObject->m_motionComponent->LookAtYaw(m_wayPointObject->m_unk_C, 360.0f);
            m_componentSoldierAI->m_unk_28 = true;
        }
    } else {
        CWayPointObject *waypoint = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(waypointId);
        if (waypoint) {
            m_wayPointObject = waypoint;
            SetLookTarget(m_gameObject->m_motionComponent, false, glitch::core::vector3df(0.0f, 0.0f, 0.0f));
            m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(m_wayPointObject->m_unk_C, m_wayPointObject->m_zone);
            m_gameObject->m_motionComponent->LookAtYaw(m_wayPointObject->m_unk_C, 360.0f);
            m_componentSoldierAI->m_unk_28 = true;
        }
    }

    if (m_wayPointObject) {
        m_unk_6F = false;
        LeaveCover();
    }
}

CSoldierAIComponent::~CSoldierAIComponent()
{
    if (!m_gameObject->m_pool) {
        RemoveBleedingEffect();
        if (m_unk_CC) {
            m_unk_CC->ReqInvalidate();
            m_unk_CC = NULL;
        }
    }

    if (m_fpsParticleSizeAffector) {
        m_fpsParticleSizeAffector->drop();
        m_fpsParticleSizeAffector = NULL;
    }

    if (m_unk_118) {
        delete m_unk_118;
        m_unk_118 = NULL;
    }

    if (m_unk_11C) {
        delete m_unk_11C;
        m_unk_11C = NULL;
    }

    if (m_unk_128) {
        m_unk_128->remove();
        m_unk_128->drop();
    }

    if (m_unk_12C) {
        m_unk_12C->remove();
        m_unk_12C->drop();
    }

    GlobalEventManager::GetInstance()->detach(0x26, this);
    GlobalEventManager::GetInstance()->detach(0x25, this);
}

void CSoldierAIComponent::ReInit()
{
    ReinitWeapons();
    InitGloves();
    m_unk_96 = 0;
    CGameObject *gameObject = m_gameObject;
    glitch::scene::ISceneNode *sceneNode = gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop2-node");
    m_unk_60 = sceneNode;
    CWeaponComponent *weaponComponent = m_weaponComponent;
    if (weaponComponent != 0 && sceneNode != 0 && weaponComponent->m_componentWeapon->m_unk_C) {
        sceneNode->addChild(weaponComponent->m_unk_38);
    }
    m_unk_7C = 0;
    m_hitByExplosive = 0;
    RemoveBleedingEffect();
    if (m_unk_CC) {
        m_unk_CC->ReqInvalidate();
        m_unk_CC = 0;
    }
    m_unk_D0 = 0;
    m_unk_D4 = 0;
    m_unk_DC = 0;
    m_unk_C8 = 0;
}

void CSoldierAIComponent::Update(int delta)
{
    const bool isOutside = m_gameObject->m_pool && (!m_wayPointObject || !m_wayPointObject->m_unk_34 || (m_wayPointObject->m_zone && m_wayPointObject->m_zone->m_unk_8C <= 0));
    if (isOutside)
        m_unk_E0 = true;
    else
        m_unk_E0 = false;

    if (!m_unk_CC && m_gameObject->IsDead()) {
        CMotionComponent *motion = m_gameObject->m_motionComponent;
        if (motion && (motion->m_unk_16C == 3 || motion->m_unk_16C == 4)) {
            NPCAnimationComponent *animation = m_gameObject->m_npcAnimationComponent;
            if (animation && animation->IsCurrentAnimFinished()) {
                DoDropBloodDecal();
                m_unk_D0 = 0;
                m_unk_D4 = 0;
            }
        }
    }

    if (m_unk_D0 > 0) {
        m_unk_D0 -= delta;
        if (m_unk_D0 <= 0) {
            DoDropBloodDecal();
            m_unk_D0 = 0;
        }
    }

    if (m_unk_D4 > 0) {
        m_unk_D4 -= delta;
        if (m_unk_D4 <= 0) {
            if (m_unk_CC) {
                m_unk_CC->ReqInvalidate();
                m_unk_CC = NULL;
            }
            m_unk_D4 = 0;
        }
    }

    if (m_unk_DC > 0) {
        UpdateBleedingEffect();
        m_unk_DC -= delta;
        if (m_unk_DC <= 0)
            RemoveBleedingEffect();
    }

    if (!m_gameObject->m_npcAnimationComponent->ShootAnimRunning()) {
        if (m_weaponComponent->ShootSoundLoops())
            m_weaponComponent->StopPlayingShootSound(false);
    }

    m_unk_48.clear();
    m_unk_48.push_back(CLevel::GetLevel()->GetPlayer());

    CStateAutomatComponent::Update(delta);

    if (m_unk_6F && m_unk_80 == 6) {
        if (m_gameObject->m_npcAnimationComponent->IsCurrentAnimFinished())
            m_gameObject->m_npcAnimationComponent->PlayAnimation(NPC_IDLE_STANDING_ANIM_NAMES[random(0, 2)], 0xb4, false);
    }

    UpdateHitsTaken();

    if (m_gameObject->IsDead())
        m_unk_114 += delta;
    else
        m_unk_114 = 0;

    if (m_isAutomatEnabled) {
        if (m_unk_78)
            m_unk_74 += delta;
        UpdateRandomTalkSounds(delta);
        m_unk_A0 += delta;

        if (CLevel::GetLevel()->m_weaponManager->m_unk_104.m_unk_0 == m_gameObject)
            m_unk_90 += delta;
        else
            m_unk_90 = 0;
    }

    if (m_weaponComponent && m_unk_124)
        m_unk_124->addChild(m_weaponComponent->m_unk_34);

    if (m_isAutomatEnabled)
        CheckJumpZones();
}

void CSoldierAIComponent::OnEvent(int event, const void *data)
{
    CStateAutomatComponent::OnEvent(event, data);
    if (event == 10) {
        CAIController::GetInstance()->UnregisterEnemy(m_gameObject);
        if (m_unk_CC) {
            m_unk_CC->ReqInvalidate();
            m_unk_CC = NULL;
        }
        if (!m_unk_C8)
            StartBleedingEffect();
    }
    CGameObject *gameObject = m_gameObject;
    if (gameObject->m_healthComponent->m_unk_14 <= 0.0f)
        return;

    switch (event) {
    case 17:
        if (gameObject->IsVisible() && !(m_gameObject->m_healthComponent->m_unk_14 <= 0.0f))
            CAIController::GetInstance()->RegisterEnemy(m_gameObject);
        break;
    case 18:
        CAIController::GetInstance()->UnregisterEnemy(gameObject);
        break;
    case 14: {
        const NamedEvent *namedEvent = static_cast<const NamedEvent *>(data);
        const char *name = namedEvent->name;
        if (strcmp(name, "setWaypoint") == 0) {
            const int waypointId = namedEvent->values[0];
            CWayPointObject *waypoint = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(waypointId);
            if (waypoint)
                m_wayPointObject = waypoint;
        } else if (strcmp(name, "Crouch") == 0) {
            m_unk_6C = true;
        } else if (strcmp(name, "Stand") == 0) {
            m_unk_6D = true;
        }
        break;
    }
    case 5: {
        const char *name = static_cast<const NamedEvent *>(data)->name;
        if (strcmp(name, "WEAPON_SWAP") == 0) {
            SwitchToSecondaryWeapon();
            m_gameObject->m_npcAnimationComponent->SetMoveAnimations(m_weaponComponent->m_componentWeapon->m_unk_8);
        } else if (strcmp(name, "MELEE_HIT") == 0) {
            CGameObject *target = gameObject->m_awarenessComponent->m_unk_78;
            if (target && (gameObject->m_unk_58 - target->m_unk_58).getLengthSQ() < 19600.0f) {
                CDamage damage(0.0f, 0, -1, 0, glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0x1e);
                damage.m_gameObject = gameObject;
                damage.m_unk_2D = true;
                target->ReceiveDamage(damage);
            }
        }
        break;
    }
    case 4:
        if (m_coverPoint) {
            const int distance = static_cast<int>((m_coverPoint->m_unk_C - gameObject->m_unk_58).getLengthSQ());
            if (distance < 2500.0f) {
                m_unk_78 = true;
                m_unk_74 = 0;
                gameObject->m_motionComponent->LockTarget(gameObject->m_awarenessComponent->m_unk_78);
            }
        } else if (m_wayPointObject) {
            const int distance = static_cast<int>((m_wayPointObject->m_unk_C - gameObject->m_unk_58).getLengthSQ());
            const float range = m_wayPointObject == CLevel::GetLevel()->GetPlayerComponent()->m_wayPointObject ? 90000.0f : 14400.0f;
            if (distance < range) {
                CWayPointObject *next = m_wayPointObject->m_wayPointObject;
                if (next) {
                    m_wayPointObject = next;
                    SetLookTarget(m_gameObject->m_motionComponent, false, glitch::core::vector3df(0.0f, 0.0f, 0.0f));
                    m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(m_wayPointObject->m_unk_C, m_wayPointObject->m_zone);
                    m_gameObject->m_motionComponent->m_unk_15D = m_unk_40;
                    m_gameObject->m_motionComponent->LookAtYaw(m_wayPointObject->m_unk_C, 360.0f);
                } else {
                    m_wayPointObject = NULL;
                    m_unk_40 = false;
                }
            }
        }
        break;
    case 7: {
        const CDamage *damage = static_cast<const CDamage *>(data);
        if (damage->m_gameObject)
            AttackedByTeam(damage->m_gameObject->GetTeam(), true);
        break;
    }
    }
}

void CSoldierAIComponent::onEvent(const IEvent *event, const EventManager *)
{
    if (event->m_unk_4 == 0x26) {
        if (m_wayPointObject == static_cast<const EvGenericParam *>(event)->m_param) {
            m_wayPointObject = NULL;
            m_gameObject->m_motionComponent->StopMotion(false);
        }
    } else if (event->m_unk_4 == 0x25) {
        const void *object = static_cast<const EvGenericParam *>(event)->m_param;
        if (m_unk_D8 && object == m_unk_D8)
            RemoveBleedingEffect();
        if (m_unk_CC && object == m_unk_CC) {
            m_unk_CC->ReqInvalidate();
            m_unk_CC = NULL;
        }
    } else if (event->m_unk_4 == 0x24) {
        const EvMakeNoise *noise = static_cast<const EvMakeNoise *>(event);
        if (__builtin_fabsf((noise->m_position - m_gameObject->m_unk_58).getLength()) < noise->m_unk_14)
            m_unk_B4 = true;
    }
}

void CSoldierAIComponent::Fire(CGameObject *target, int playAnimation)
{
    if (m_unk_80 == 14)
        return;

    m_gameObject->GetSceneNode()->updateAbsolutePosition(true);
    const glitch::core::vector3df muzzlePosition = m_weaponComponent->GetMuzzleNode()->getAbsolutePosition();
    const glitch::core::vector3df muzzle(muzzlePosition.X, muzzlePosition.Y, muzzlePosition.Z);
    glitch::core::vector3df direction;
    if (target)
        direction = (target->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, target->GetHeight() * 0.9f) - muzzle).normalize();
    else
        direction = m_gameObject->m_unk_A8;

    const float verticalAngle = getRand(m_componentSoldierAI->m_unk_30 * -0.5f, m_componentSoldierAI->m_unk_30 * 0.5f);
    const float horizontalAngle = getRand(m_componentSoldierAI->m_unk_2C * -0.5f, m_componentSoldierAI->m_unk_2C * 0.5f);
    const glitch::core::vector3df right = glitch::core::vector3df(0.0f, 0.0f, 1.0f).crossProduct(direction);
    const glitch::core::vector3df up = right.crossProduct(direction);
    const float horizontal = tanf(horizontalAngle * glitch::core::DEGTORAD);
    const float vertical = tanf(verticalAngle * glitch::core::DEGTORAD);
    m_weaponComponent->m_gameObject = m_gameObject;
    m_weaponComponent->Shoot(glitch::core::line3df(muzzle, direction + (up * vertical + right * horizontal) * 10000.0f + muzzle), m_gameObject->m_unk_CC);

    if (playAnimation) {
        const float duration = m_weaponComponent->m_ammo ? 0.7f : 0.2f;
        std::string animation(NPC_SHOOT_ANIM_NAMES[m_weaponComponent->m_componentWeapon->m_unk_8][0]);
        if (m_weaponComponent->m_componentWeapon->m_unk_C && !m_weaponComponent->m_unk_79)
            animation.append("_left");
        m_gameObject->m_npcAnimationComponent->ShootAnimStart(animation.c_str(), false, 1.0f, duration);
        const float fireRate = m_weaponComponent->GetFireRate(CBulletTime::GetInstance()->IsActive());
        m_gameObject->m_npcAnimationComponent->SetShootAnimScale(m_gameObject->m_npcAnimationComponent->GetShootingAnimDuration() / fireRate);
    }

    CZonesManager *zonesManager = CZonesManager::GetInstance();
    for (std::vector<CZone *>::const_iterator zoneIt = zonesManager->m_unk_24.begin(); zoneIt != zonesManager->m_unk_24.end(); ++zoneIt) {
        CZone *zone = *zoneIt;
        if (zone->m_unk_8C > 0) {
            for (std::vector<CGameObject *>::const_iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); ++it) {
                CGameObject *object = *it;
                CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(object->GetComponent(SOLDIER_AI_COMPONENT));
                if (soldier && object != m_gameObject)
                    soldier->m_unk_8C = true;
            }
        }
    }
}

void CSoldierAIComponent::Init()
{
    m_unk_96 = false;
    m_gameObject->m_healthComponent->m_unk_38.AddComponent(this);
    m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);
    m_gameObject->m_npcAnimationComponent->m_unk_108.AddComponent(this);
    m_gameObject->m_npcAnimationComponent->m_unk_A0.AddComponent(this);
    m_gameObject->m_npcAnimationComponent->m_unk_D4.AddComponent(this);
    m_gameObject->m_motionComponent->m_componentListenerArray.AddComponent(this);
    m_gameObject->m_componentListenerArray.AddComponent(this);
    m_gameObject->attach(0x24, this);
    m_unk_48.clear();
    m_unk_88 = m_componentSoldierAI->m_unk_24.c_str();
    m_unk_98 = getRand() % 3001 + 3000;
    m_unk_E0 = false;
    m_team = m_componentSoldierAI->m_unk_3C;
    for (int i = 0; i < m_componentSoldierAI->m_unk_40.size(); ++i) {
        if (m_componentSoldierAI->m_unk_40[i].m_unk_4 == 2)
            m_unk_BC.push_back(m_componentSoldierAI->m_unk_40[i].m_unk_0);
    }
    InitWeapons();
    ReInit();
    m_unk_54 = m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Head-node");
    m_unk_58 = m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Neck-node");
    m_unk_5C = m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Spine1-node");
    m_unk_C8 = false;
}

void CSoldierAIComponent::InitWeapons()
{
    CGameObjectManager *objectManager = CLevel::GetLevel()->m_gameObjectManager;
    m_unk_124 = m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_Prop1-node");
    if (m_unk_124)
        m_unk_124->getParent()->getUID();

    if (m_componentSoldierAI->m_unk_54 > 0)
        ReplaceWeaponsWithRandomWeapons();

    if (m_componentSoldierAI->m_unk_58 > 0) {
        if (!m_unk_118)
            m_unk_118 = objectManager->CreateObjectFromLibrary(m_componentSoldierAI->m_unk_58, NULL, NULL);
    } else {
        if (!m_unk_118)
            m_unk_118 = objectManager->CreateObjectFromLibrary(DEFAULT_WEAPON, NULL, NULL);
    }

    if (m_componentSoldierAI->m_unk_60 > 0) {
        if (!m_unk_11C)
            m_unk_11C = objectManager->CreateObjectFromLibrary(m_componentSoldierAI->m_unk_60, NULL, NULL);
    } else {
        if (!m_unk_11C)
            m_unk_11C = objectManager->CreateObjectFromLibrary(DEFAULT_WEAPON, NULL, NULL);
    }

    ReinitWeapons();
    if (m_weaponComponent && m_unk_124)
        m_unk_124->addChild(m_weaponComponent->m_unk_34);
}

void CSoldierAIComponent::AttackedByTeam(int team, bool notifyTeam)
{
    if (IsEnemy(team))
        return;

    if (notifyTeam) {
        CZonesManager *zonesManager = CZonesManager::GetInstance();
        for (std::vector<CZone *>::const_iterator zoneIt = zonesManager->m_unk_24.begin(); zoneIt != zonesManager->m_unk_24.end(); zoneIt = zoneIt + 1) {
            CZone *zone = *zoneIt;
            if (zone->m_unk_8C > 0) {
                for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); it++) {
                    CGameObject *object = *it;
                    if (object == m_gameObject)
                        continue;
                    if (object->IsVisible() && !object->IsDead()) {
                        CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(object->GetComponent(SOLDIER_AI_COMPONENT));
                        if (soldier && soldier->m_team == m_team)
                            soldier->AttackedByTeam(team, false);
                    }
                }
            }
        }
    }

    for (int i = 0; i != m_componentSoldierAI->m_unk_40.size(); ++i) {
        if (m_componentSoldierAI->m_unk_40[i].m_unk_0 == team && m_componentSoldierAI->m_unk_40[i].m_unk_4 == 1) {
            m_unk_BC.push_back(team);
            return;
        }
    }
}


bool CSoldierAIComponent::IsEnemy(int team)
{
    return std::find(m_unk_BC.begin(), m_unk_BC.end(), team) != m_unk_BC.end();
}

int CSoldierAIComponent::SA_CheckCondition(const StateAutomat::State &state, int condition)
{
    switch (condition) {
    case 39:
        return m_wayPointObject != NULL;
    case 106:
        return m_gameObject->m_motionComponent->m_unk_24 != 0;
    case 41:
        return m_weaponComponent->m_ammo <= 0;
    case 42:
        return !m_gameObject->m_npcAnimationComponent->ShootAnimRunning() && m_gameObject->m_awarenessComponent && m_gameObject->m_awarenessComponent->m_unk_55;
    case 44: {
        bool isShooting = CLevel::GetLevel()->GetPlayerComponent()->ShootAnimRunning();
        if (m_unk_8C) {
            m_unk_8C = false;
            isShooting = true;
        }
        return isShooting;
    }
    case 45:
        return m_unk_8D;
    case 46:
        return m_unk_90;
    case 47:
        return m_componentSoldierAI->m_unk_C;
    case 48:
        return !m_gameObject->m_motionComponent->m_unk_154;
    case 49:
        return (m_gameObject->m_unk_58 - m_gameObject->m_awarenessComponent->m_unk_78->m_unk_58).getLengthSQ() < 19600.0f;
    case 51: {
        CGameObject *target = m_gameObject->m_awarenessComponent->m_unk_78;
        if (!target)
            return 0;
        return (m_gameObject->m_unk_58 - target->m_unk_58).getLengthSQ() < 90000.0f;
    }
    case 50:
        return m_gameObject->m_motionComponent->m_unk_15C;
    case 55:
        return m_unk_E0;
    case 52:
        return m_unk_94;
    case 53:
        return m_unk_95;
    case 54:
        return m_unk_96;
    case 61:
        return m_unk_6E;
    case 222:
        return m_unk_6F;
    case 63:
        return m_unk_6C;
    case 62:
        return m_unk_6D;
    case 56:
        return std::find(m_unk_1C.begin(), m_unk_1C.end(), 7) != m_unk_1C.end();
    case 57: {
        const int index = std::find(m_unk_1C.begin(), m_unk_1C.end(), 7) - m_unk_1C.begin();
        if (index >= m_unk_1C.size())
            return 0;
        return static_cast<const CDamage *>(m_unk_28[index])->m_unk_C == 1;
    }
    case 58:
        return m_unk_EC.size();
    case 76:
        return m_unk_79;
    case 77:
        return m_unk_78;
    case 78:
        return m_unk_74;
    case 79:
        if (!m_coverPoint)
            return 0;
        return (m_coverPoint->m_unk_24 & 1) != 0;
    case 80:
        return (m_coverPoint->m_unk_24 >> 2) & 1;
    case 82:
        if (!m_coverPoint)
            return 0;
        return CheckCoverIsSafe(m_coverPoint);
    case 67:
        if (!m_coverPoint)
            return 0;
        return CheckCanJumpToCover(m_coverPoint);
    case 68:
        if (!m_coverPoint)
            return 0;
        return IsNearCover(m_coverPoint);
    case 69:
        return m_coverPoint != NULL;
    case 66:
        return m_gameObject->m_motionComponent->m_unk_20;
    case 40:
        return m_componentSoldierAI->m_unk_28;
    case 75:
        return m_componentSoldierAI->m_unk_34;
    case 72:
        return CLevel::GetLevel()->GetPlayerComponent()->IsHeadButtTarget(m_gameObject);
    case 70:
        return m_unk_7C;
    case 73:
        return m_unk_A0;
    case 71:
        return m_unk_B4;
    case 65:
        return m_unk_80;
    case 74:
        return m_unk_84;
    case 34:
        return CheckFriendlyFire();
    case 43:
        return 0;
    default:
        return CStateAutomatComponent::SA_CheckCondition(state, condition);
    }
}

CSoldierAIComponent::CSoldierAIComponent(CGameObject *gameObject)
    : CStateAutomatComponent(gameObject)
    , m_wayPointObject(NULL)
    , m_unk_40(false)
    , m_unk_44(0)
    , m_unk_54(NULL)
    , m_unk_58(NULL)
    , m_unk_5C(NULL)
    , m_unk_64(0)
    , m_unk_68(0)
    , m_unk_6C(false)
    , m_unk_6D(false)
    , m_unk_6E(false)
    , m_unk_6F(false)
    , m_coverPoint(NULL)
    , m_unk_74(0)
    , m_unk_78(false)
    , m_unk_79(false)
    , m_unk_7C(0)
    , m_unk_80(0)
    , m_unk_84(false)
    , m_unk_88(NULL)
    , m_unk_8C(false)
    , m_unk_8D(false)
    , m_unk_90(0)
    , m_unk_94(false)
    , m_unk_95(false)
    , m_unk_96(false)
    , m_unk_98(0)
    , m_unk_9C(0)
    , m_unk_A0(0)
    , m_unk_B0(0)
    , m_unk_B4(false)
    , m_unk_C8(false)
    , m_unk_CC(NULL)
    , m_unk_D0(0)
    , m_unk_D4(0)
    , m_unk_D8(NULL)
    , m_unk_DC(0)
    , m_hitByExplosive(false)
    , m_fpsParticleSizeAffector(NULL)
    , m_unk_118(NULL)
    , m_unk_11C(NULL)
    , m_weaponComponent(NULL)
    , m_unk_128(NULL)
    , m_unk_12C(NULL)
{
    m_unk_48.reserve(1);
    GlobalEventManager::GetInstance()->attach(0x26, this);
    GlobalEventManager::GetInstance()->attach(0x25, this);
}

void CSoldierAIComponent::UpdateHitsTaken()
{
    const int now = CBulletTime::GetInstance()->GetPlayTime();
    while (!m_unk_EC.empty() && now - m_unk_EC.front().second > 50)
        m_unk_EC.pop_front();
}

void CSoldierAIComponent::PushHitTaken(CGameObject *source)
{
    m_unk_EC.push_back(std::pair<CGameObject *, int>(source, CBulletTime::GetInstance()->GetPlayTime()));
}

int CSoldierAIComponent::CheckJumpZones()
{
    CZone *zone = m_gameObject->m_unk_CC;
    for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); ++it) {
        CGameObject *object = *it;
        if (object->m_unk_7C != JUMP_ZONE)
            continue;

        CJumpZoneComponent *jumpZone = static_cast<CJumpZoneComponent *>(object->GetComponent(JUMP_ZONE_COMPONENT));
        glitch::core::vector3df normal(0.0f, 0.0f, 0.0f);
        bool isForward = true;
        if (jumpZone->CheckTarget(m_gameObject, (m_gameObject->m_unk_58 - m_gameObject->m_unk_C0) * 1000.0f / CBulletTime::GetInstance()->GetTimeDelta(), normal, isForward)) {
            EnableAutomat(false);
            const Capsule capsule(m_wayPointObject->m_unk_C, m_wayPointObject->m_unk_C, 1.0f);
            if (jumpZone->CheckIntersection(capsule))
                m_wayPointObject = NULL;

            char script[512];
            sprintf(script, "function jump ()\n\tPlayAnimationWait(%d, \"%s\")\n\tEnableAI(%d, true)\nend\nStartInNewThread(jump)\n",
                    m_gameObject->m_unk_54, "mc_jump_over_fence_sprint", m_gameObject->m_unk_54);
            CLuaScriptManager::GetInstance()->LoadFromString(script);
            break;
        }
    }
}

bool CSoldierAIComponent::CheckCanJumpToCover(const CCoverPoint *coverPoint)
{
    glitch::core::vector3df coverPosition;
    coverPosition = coverPoint->m_unk_C;
    glitch::core::vector3df position;
    position = m_gameObject->m_unk_58;
    const glitch::core::vector3df offset = coverPosition - position;
    const float jumpLength = m_gameObject->m_motionComponent->GetForwardJumpLen();
    if (__builtin_fabsf(offset.getLength() - jumpLength) > 30.0f)
        return false;

    CZone *coverZone = NULL;
    if (coverPoint->m_gameObject)
        coverZone = coverPoint->m_gameObject->m_unk_CC;
    return CLevel::GetLevel()->VisibilityCheck(position + glitch::core::vector3df(0.0f, 0.0f, 10.0f), m_gameObject->m_unk_CC,
                                               coverPosition + glitch::core::vector3df(0.0f, 0.0f, 10.0f), coverZone, true, true);
}

bool CSoldierAIComponent::IsNearCover(const CCoverPoint *coverPoint)
{
    const glitch::core::vector3df offset = coverPoint->m_unk_C - m_gameObject->m_unk_58;
    return m_gameObject->m_motionComponent->GetForwardJumpLen() > offset.getLength();
}

void CSoldierAIComponent::DoDropBloodDecal()
{
    if (m_unk_80 != 14 && !Application::GetInstance()->m_unk_AF) {
        if (!m_unk_CC)
            m_unk_CC = CLevel::GetLevel()->GetElementById(0x2383, true, false);
        if (!m_unk_CC)
            return;

        CDecalComponent *decal = static_cast<CDecalComponent *>(m_unk_CC->GetComponent(DECAL_COMPONENT));
        if (decal) {
            float scale = 1.0f;
            if (m_unk_D4 == 0 && (m_hitByExplosive || CGameSettings::GetInstance()->m_unk_C))
                scale = m_hitByExplosive ? 2.0f : 1.5f;
            decal->SetScaleTarget(scale);
        }
        m_unk_CC->Enable(true);
        m_unk_CC->SetZone(NULL);
        m_unk_CC->SetPosition(m_gameObject->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, 2.0f));
        m_unk_CC->ResetOldPosition();
        m_unk_CC->RotateYaw(getRand(0.0f, 360.0f));
        m_unk_CC->SetZone(m_gameObject->m_unk_CC);
    }
}

void CSoldierAIComponent::NotifyAllForMeleeFight(bool isFighting)
{
    CZonesManager *zonesManager = CZonesManager::GetInstance();
    for (std::vector<CZone *>::const_iterator zoneIt = zonesManager->m_unk_24.begin(); zoneIt != zonesManager->m_unk_24.end(); ++zoneIt) {
        CZone *zone = *zoneIt;
        if (zone->m_unk_8C > 0) {
            for (std::vector<CGameObject *>::iterator it = zone->m_unk_54.begin(); it != zone->m_unk_54.end(); ++it) {
                CGameObject *object = *it;
                CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(object->GetComponent(SOLDIER_AI_COMPONENT));
                if (soldier && object != m_gameObject)
                    soldier->m_unk_8D = isFighting;
            }
        }
    }
}

void CSoldierAIComponent::SaveLoad(CMemoryStream *stream)
{
    CStateAutomatComponent::SaveLoad(stream);
    stream->Read(m_unk_64);
    stream->Read(m_unk_68);
    stream->Read(m_unk_6C);
    stream->Read(m_unk_6D);
    stream->Read(m_unk_6E);
    stream->Read(m_unk_6F);
    const int coverId = stream->ReadInt();
    if (coverId) {
        CZone *zone = m_gameObject->m_unk_CC;
        for (std::list<TCoverObject>::iterator it = zone->m_unk_78.begin(); it != zone->m_unk_78.end(); ++it) {
            CCoverPoint *coverPoint = it->m_unk_0;
            if (coverPoint->m_gameObject->m_unk_54 == coverId) {
                m_coverPoint = coverPoint;
                break;
            }
        }
    } else {
        m_coverPoint = NULL;
    }
    const int waypointId = stream->ReadInt();
    if (waypointId)
        m_wayPointObject = CLevel::GetLevel()->GetZonesManager()->FindWayPoint(waypointId);
    else
        m_wayPointObject = NULL;
    stream->Read(m_unk_74);
    stream->Read(m_unk_78);
    stream->Read(m_unk_79);
    stream->Read(m_unk_7C);
    stream->Read(m_unk_80);
    stream->Read(m_unk_84);
    stream->Read(m_unk_8C);
    stream->Read(m_unk_8D);
    stream->Read(m_unk_98);
    stream->Read(m_unk_A0);
    stream->Read(m_unk_B4);
}

void CSoldierAIComponent::SaveSave(CMemoryStream *stream)
{
    CStateAutomatComponent::SaveSave(stream);
    stream->Write(m_unk_64);
    stream->Write(m_unk_68);
    stream->Write(m_unk_6C);
    stream->Write(m_unk_6D);
    stream->Write(m_unk_6E);
    stream->Write(m_unk_6F);
    if (m_coverPoint)
        stream->WriteInt(m_coverPoint->m_gameObject->m_unk_54);
    else
        stream->WriteInt(0);
    if (m_wayPointObject)
        stream->WriteInt(m_wayPointObject->m_unk_4);
    else
        stream->WriteInt(0);
    stream->Write(m_unk_74);
    stream->Write(m_unk_78);
    stream->Write(m_unk_79);
    stream->Write(m_unk_7C);
    stream->Write(m_unk_80);
    stream->Write(m_unk_84);
    stream->Write(m_unk_8C);
    stream->Write(m_unk_8D);
    stream->Write(m_unk_98);
    stream->Write(m_unk_A0);
    stream->Write(m_unk_B4);
}

void CSoldierAIComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentSoldierAI = new CComponentSoldierAI();
        m_componentSoldierAI->Load(stream);
    } else {
        m_componentSoldierAI = static_cast<CComponentSoldierAI *>(IComponent::m_unk_8);
    }
    CStateAutomatComponent::Load(m_componentSoldierAI->m_unk_4);
    m_unk_64 = m_unk_68 = m_componentSoldierAI->m_unk_14;
    m_unk_80 = m_componentSoldierAI->m_unk_38;
    EnableAutomat(m_componentSoldierAI->m_unk_8);
    m_fpsParticleSizeAffector = new CFpsParticleSizeAffector(100.0f, 100.0f, 0, 0.0f, 1.0f);
}

void CSoldierAIComponent::ResetComponent()
{
    CStateAutomatComponent::ResetComponent();
    m_unk_6C = 0;
    m_unk_6D = 0;
    m_unk_6E = 0;
    m_unk_6F = 0;
    m_unk_90 = 0;
    m_coverPoint = 0;
    m_unk_74 = 0;
    m_unk_78 = 0;
    m_unk_A0 = 0;
    m_unk_B4 = 0;
    m_unk_40 = 0;
    m_unk_8C = 0;
    m_unk_8D = 0;
    m_unk_94 = 0;
    m_unk_95 = 0;
    m_wayPointObject = 0;
    m_unk_96 = 0;
    m_isAutomatEnabled = m_componentSoldierAI->m_unk_8;
    m_unk_C8 = 0;
}

void CSoldierAIComponent::EnableAutomat(bool enabled)
{
    if (!IsAutomatEnabled() && enabled && m_wayPointObject)
        m_gameObject->m_motionComponent->StartRunToPositionUsingNavMesh(m_wayPointObject->m_unk_C, m_wayPointObject->m_zone);
    CStateAutomatComponent::EnableAutomat(enabled);
    if (!enabled)
        m_gameObject->m_motionComponent->StopMotion(false);
}

Structs::GameObjectState *CSoldierAIComponent::SA_CreateStateData(int value, CMemoryStream *memoryStream)
{
    if (value != 2) {
        return CStateAutomatComponent::SA_CreateStateData(value, memoryStream);
    }
    Structs::GameObjectState *gameObjectState = new Structs::GameObjectState;
    gameObjectState->Read(memoryStream);
    return gameObjectState;
}

GameObjectState *CSoldierAIComponent::SA_CreateState(StateAutomat &automat, const Structs::SA_State &state)
{
    if (state.m_unk_0 == 2)
        return new IdleState(automat, static_cast<const Structs::IdleState &>(state), m_gameObject);
    return CStateAutomatComponent::SA_CreateState(automat, state);
}

void CSoldierAIComponent::SA_OnFocusGain(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusGain(state);
}

void CSoldierAIComponent::SA_OnUpdate(StateAutomat::State &state, int value)
{
    CStateAutomatComponent::SA_OnUpdate(state, value);
}

void CSoldierAIComponent::SA_OnFocusLost(StateAutomat::State &state)
{
    CStateAutomatComponent::SA_OnFocusLost(state);
}

void CSoldierAIComponent::StopShootSound()
{
    m_weaponComponent->StopPlayingShootSound(0);
}

void CSoldierAIComponent::GetNewPosition(glitch::core::vector3df &position, bool isNarrow)
{
    const glitch::core::vector3df backward = -m_gameObject->m_unk_A8;
    glitch::core::matrix4 rotation;
    const int angle = (isNarrow ? 0 : 30) + random(isNarrow ? 15 : 30);
    const int side = random(100) < 50 ? 1 : -1;
    rotation.setRotationDegrees(glitch::core::vector3df(0.0f, 0.0f, angle * side));
    glitch::core::vector3df direction;
    rotation.transformVect(direction, backward);
    position = direction * 300.0f + m_gameObject->m_unk_58;
    if (m_gameObject->m_unk_CC && m_gameObject->m_unk_CC->GetNavMesh()) {
        const glitch::core::vector3df closest = m_gameObject->m_unk_CC->GetNavMesh()->GetClosestPointOnMesh(position);
        position = closest;
    }
}

void CSoldierAIComponent::UpdateRandomTalkSounds(int delta)
{
    if (m_unk_98 < delta) {
        if (!m_gameObject->IsDead() && m_gameObject->m_awarenessComponent->m_unk_56 && m_gameObject->GetComponent(ENEMY_SOUNDS_COMPONENT))
            static_cast<CEnemySoundsComponent *>(m_gameObject->GetComponent(ENEMY_SOUNDS_COMPONENT))->PlayTalkSound();
    } else {
        m_unk_98 -= delta;
    }
}

bool CSoldierAIComponent::CheckFriendlyFire()
{
    CGameObject *target = m_gameObject->m_awarenessComponent->m_unk_78;
    if (!target)
        return false;

    glitch::core::vector3df muzzle;
    muzzle = m_weaponComponent->GetMuzzleNode()->getAbsolutePosition();
    const Capsule capsule(muzzle, target->m_unk_58 + glitch::core::vector3df(0.0f, 0.0f, target->GetHeight() * 0.9f), 0.0f);
    TTarget firstTarget;
    TTarget secondTarget;
    CLevel::GetLevel()->GetTargetHitByRay(firstTarget, secondTarget, capsule, m_gameObject, true, 0);
    if (firstTarget.m_unk_0 && !m_gameObject->IsEnemy(firstTarget.m_unk_0))
        return true;
    return false;
}

void CSoldierAIComponent::StartBleedingEffect()
{
    if (!m_hitByExplosive && !CGameSettings::GetInstance()->m_unk_C)
        return;

    const int chance = m_hitByExplosive ? 80 : 60;
    if (random(100) >= chance)
        return;

    if (!m_unk_D8)
        m_unk_D8 = CLevel::GetLevel()->GetElementById(0x34c6, true, true);
    if (!m_unk_D8)
        return;

    CEffectComponent *effect = static_cast<CEffectComponent *>(m_unk_D8->GetComponent(EFFECT_COMPONENT));
    if (!effect) {
        m_unk_D8->ReqInvalidate();
        m_unk_D8 = NULL;
        return;
    }

    effect->Loop(10);
    effect->AddAffector(m_fpsParticleSizeAffector);
    CGlobalRootSceneNode *root = g_sceneManager->m_globalRootSceneNode;
    root->addChild(m_unk_D8->GetSceneNode());
    if (m_unk_5C)
        m_unk_D8->SetPosition(m_unk_5C->getAbsolutePosition());
    else
        m_unk_D8->SetPosition(m_gameObject->GetSceneNode()->getPosition());
    effect->SetVisible(true);
    effect->Restart(false);
    m_unk_DC = 100;
}

void CSoldierAIComponent::UpdateBleedingEffect()
{
    if (m_unk_D8 && m_unk_5C) {
        glitch::core::vector3d<float> a_vector3d = m_unk_5C->getAbsolutePosition();
        m_unk_D8->SetPosition(a_vector3d);
    }
}

void CSoldierAIComponent::RemoveBleedingEffect()
{
    if (!m_unk_D8) {
        return;
    }
    CEffectComponent *effectComponent = static_cast<CEffectComponent *>(m_unk_D8->GetComponent(0x47));
    effectComponent->RemoveAffector(m_fpsParticleSizeAffector);
    effectComponent->UnLoop();
    m_unk_D8->ReqInvalidate();
    m_unk_D8 = 0;
}

void CSoldierAIComponent::ReplaceWeaponsWithRandomWeapons()
{
    if (m_componentSoldierAI->m_unk_54 >= CLevel::GetLevel()->m_componentLevelProperties->m_unk_50.size())
        return;

    const std::vector<CContainerPrimaryWeapon> &primary =
        CLevel::GetLevel()->m_componentLevelProperties->m_unk_50[m_componentSoldierAI->m_unk_54 - 1].m_unk_0;
    const int primaryChance = random(primary.back().m_unk_4);
    for (std::vector<CContainerPrimaryWeapon>::const_iterator it = primary.begin(); it != primary.end(); ++it) {
        if (primaryChance < it->m_unk_4) {
            m_componentSoldierAI->m_unk_58 = it->m_unk_0;
            break;
        }
    }

    const std::vector<CContainerSecondaryWeapon> &secondary =
        CLevel::GetLevel()->m_componentLevelProperties->m_unk_50[m_componentSoldierAI->m_unk_54 - 1].m_unk_C;
    const int secondaryChance = random(secondary.back().m_unk_4);
    for (std::vector<CContainerSecondaryWeapon>::const_iterator it = secondary.begin(); it != secondary.end(); ++it) {
        if (secondaryChance < it->m_unk_4) {
            m_componentSoldierAI->m_unk_60 = it->m_unk_0;
            break;
        }
    }
}

void CSoldierAIComponent::ReinitWeapons()
{
    int number;
    CWeaponComponent *weaponComponent;
    if (m_unk_11C) {
        weaponComponent = static_cast<CWeaponComponent *>(m_unk_11C->GetComponent(0x1e));
        m_weaponComponent = weaponComponent;
        if (weaponComponent) {
            weaponComponent->Init();
            number = m_weaponComponent->GetClipSize();
            m_weaponComponent->SetAmmo(number);
        }
        m_unk_11C->SetVisible(0);
    }
    if (m_unk_118) {
        weaponComponent = static_cast<CWeaponComponent *>(m_unk_118->GetComponent(0x1e));
        m_weaponComponent = weaponComponent;
        if (weaponComponent) {
            weaponComponent->Init();
            number = m_weaponComponent->GetClipSize();
            m_weaponComponent->SetAmmo(number);
        }
        m_unk_118->SetVisible(1);
    }
    m_gameObject->m_npcAnimationComponent->SetMoveAnimations(m_weaponComponent->m_componentWeapon->m_unk_8);
}

bool CSoldierAIComponent::CheckCoverIsSafe(const CCoverPoint *coverPoint)
{
    if (m_componentSoldierAI->m_unk_3C == 0) {
        CGameObject *target = m_gameObject->m_awarenessComponent->m_unk_78;
        if (target && target->m_unk_175)
            return true;
    }

    glitch::core::vector3df coverPosition;
    coverPosition = coverPoint->m_unk_C;
    coverPosition.Z = 0.0f;
    const int count = m_unk_48.size();
    for (int i = 0; i < count; ++i) {
        CGameObject *object = m_unk_48[i];
        glitch::core::vector3df normal;
        normal = coverPoint->m_unk_18;
        normal.Z = 0.0f;
        glitch::core::vector3df direction(coverPosition.X - object->m_unk_58.X, coverPosition.Y - object->m_unk_58.Y, 0.0f);
        direction.normalize();
        if (!(normal.dotProduct(direction) > coverPoint->m_unk_28))
            return false;
    }
    return true;
}

bool CSoldierAIComponent::CheckCoverIsBehind(const CCoverPoint *coverPoint)
{
    glitch::core::vector3df direction = coverPoint->m_unk_C - m_gameObject->m_unk_58;
    direction.normalize();
    return m_gameObject->m_unk_A8.dotProduct(direction) < -0.7;
}

bool CSoldierAIComponent::CanSprint()
{
    CWeaponComponent *weaponComponent = m_weaponComponent;
    return weaponComponent->IsShotgun();
}

void CSoldierAIComponent::InitGloves()
{
    if (m_componentSoldierAI->m_unk_4C.empty())
        return;

    m_unk_128 = ConstructColladaScene(m_componentSoldierAI->m_unk_4C.c_str());
    m_unk_12C = ConstructColladaScene(m_componentSoldierAI->m_unk_50.c_str());
    if (m_unk_128) {
        m_unk_128->setVisible(true);
        m_unk_128->setPosition(glitch::core::vector3df(0.0f, 0.0f, 0.0f));
        m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_L_Hand-node")->addChild(m_unk_128);
    }
    if (m_unk_12C) {
        m_unk_12C->setVisible(true);
        m_unk_12C->setPosition(glitch::core::vector3df(0.0f, 0.0f, 0.0f));
        m_gameObject->GetSceneNode()->getSceneNodeFromUID("Bip01_R_Hand-node")->addChild(m_unk_12C);
    }
}

void CSoldierAIComponent::SwitchToSecondaryWeapon()
{
    m_unk_118->SetVisible(0);
    CGameObject *gameObject = m_unk_11C;
    m_weaponComponent = static_cast<CWeaponComponent *>(gameObject->GetComponent(0x1e));
    m_unk_11C->SetVisible(1);
}

bool CSoldierAIComponent::ShouldCheckHitFrom(CGameObject *source)
{
    if (m_unk_114 > 50)
        return false;

    for (std::deque<std::pair<CGameObject *, int> >::iterator it = m_unk_EC.begin(); it != m_unk_EC.end(); ++it) {
        if (it->first == source)
            return false;
    }
    return true;
}

bool CSoldierAIComponent::CanFall()
{
    return m_componentSoldierAI->m_unk_9;
}

void CSoldierAIComponent::SetForceCover(bool value)
{
    m_componentSoldierAI->m_unk_34 = value;
}

int CSoldierAIComponent::GetMood()
{
    return m_componentSoldierAI->m_unk_C;
}

void CSoldierAIComponent::SetWeaponVisisble(bool value)
{
    m_unk_118->SetVisible(value);
    m_unk_11C->SetVisible(value);
}

void CSoldierAIComponent::DropBloodStain()
{
    m_unk_D0 = 2000;
    m_unk_D4 = 0;
}

void CSoldierAIComponent::DropBloodDecal()
{
    m_unk_D0 = 700;
    m_unk_D4 = 0xa8c;
}

void CSoldierAIComponent::SetHitByExplosive(bool value)
{
    m_hitByExplosive = value;
}

int CSoldierAIComponent::GetTeam()
{
    return m_team;
}
