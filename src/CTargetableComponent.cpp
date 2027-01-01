#include "game/CTargetableComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CBulletComponent.h"
#include "game/CCollisionBodyCapsule.h"
#include "game/CCollisionBodySphere.h"
#include "game/CCollisionComponent.h"
#include "game/CComponentTargetable.h"
#include "game/CContainerCapsule.h"
#include "game/CDamage.h"
#include "game/CEffectComponent.h"
#include "game/CFpsParticleSizeAffector.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CSoldierAIComponent.h"
#include "game/CWeaponManager.h"
#include "game/CZone.h"
#include "game/Capsule.h"
#include "game/EvBulletHit.h"
#include "game/EvBulletTravel.h"
#include "game/EvGeneric.h"
#include "game/FlashManager.h"
#include "game/GlobalEventManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "game/RemotePlayerComponent.h"
#include "game/Sphere.h"
#include "game/TTarget.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/SViewFrustum.h"
#include "Menus/HudState.h"
#include <cfloat>
#include <cstring>

namespace {

enum {
    EVENT_SIGHTED = 10,
    EVENT_ATTRIBUTE = 14,
    EV_SIGHTED = 0x20,
    EV_BULLET_TRAVEL = 0x1C,
    COMPONENT_COLLISION = 0x0E,
    COMPONENT_BULLET = 0x1A,
    COMPONENT_FRIEND = 0x2C,
    COMPONENT_SOLDIER_AI = 0x2D,
    COMPONENT_EFFECT = 0x47,
    DAMAGE_EXPLOSIVE = 3,
    DAMAGE_KNIFE = 13,
    LARGE_BLOOD_TYPE = 3,
    BLOOD_INTERVAL = 500
};

const float PLAYER_EXTRA_RADIUS = 15.0f;
const float DODGE_RADIUS = 40.0f;

inline bool IsLocalPeer(int peerId)
{
    if (peerId == MpManager::GetInstance()->m_unk_4)
        return true;
    return false;
}

}

int CTargetableComponent::m_bloodParticlesPlayedAfterLastMissed;

DEFINED_IN_HEADER(CComponentTargetable::~CComponentTargetable() {})

void CContainerCapsule::Load(CMemoryStream *stream)
{
    m_unk_0 = stream->ReadFloat();
    m_unk_4 = stream->ReadFloat();
    m_unk_8.X = stream->ReadFloat();
    m_unk_8.Y = stream->ReadFloat();
    m_unk_8.Z = stream->ReadFloat();
    m_unk_14.X = stream->ReadFloat();
    m_unk_14.Y = stream->ReadFloat();
    m_unk_14.Z = stream->ReadFloat();
    m_unk_20 = stream->ReadFloat();
    m_unk_24 = stream->ReadFloat();
    stream->ReadString(m_unk_28);
    m_unk_2C = stream->ReadInt();
}

void CComponentTargetable::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadChar() != '\0';
    m_unk_5 = stream->ReadChar() != '\0';
    m_unk_6 = stream->ReadChar() != '\0';
    m_unk_7 = stream->ReadChar() != '\0';
    m_unk_8 = stream->ReadChar() != '\0';

    int count = stream->ReadInt();
    m_unk_C.clear();
    for (int i = 0; i < count; ++i)
    {
        {
            CContainerCapsule capsule;
            m_unk_C.push_back(capsule);
        }
        m_unk_C.back().Load(stream);
    }

    stream->ReadString(m_unk_18);
    stream->ReadString(m_unk_1C);
    stream->ReadString(m_unk_20);
}

float CCollisionBodyCapsule::GetHeight()
{
    return (m_unk_2C - m_unk_38).getLength();
}

glitch::core::vector3df CCollisionBodyCapsule::GetCenter()
{
    return (m_capsule.m_unk_0 + m_capsule.m_unk_C) * 0.5f;
}

glitch::core::vector3df CCollisionBodySphere::GetCenter()
{
    return m_capsule.m_unk_C;
}

int EvBulletHit::GetSize() const
{
    return 0xc;
}

float CCollisionBodyCapsule::GetRadius()
{
    return m_capsule.m_unk_18;
}

bool CCollisionBodyCapsule::GetType()
{
    return 1;
}

float CCollisionBodySphere::GetHeight()
{
    return m_capsule.m_unk_18;
}

float CCollisionBodySphere::GetRadius()
{
    return m_capsule.m_unk_18;
}

bool CCollisionBodySphere::GetType()
{
    return false;
}

void CCollisionBody::SetParentNode(glitch::scene::ISceneNode *value)
{
    m_parentSceneNode = value;
}

glitch::scene::ISceneNode *CCollisionBody::GetParentSceneNode() const
{
    return m_parentSceneNode;
}

void CTargetableComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentTargetable = new CComponentTargetable();
        m_componentTargetable->Load(stream);
    } else {
        m_componentTargetable = static_cast<CComponentTargetable *>(IComponent::m_unk_8);
    }

    if (!m_componentTargetable) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x7c,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/TargetableComponent.cpp");
    }

    m_unk_44 = new CFpsParticleSizeAffector(300.0f, 300.0f, 0, 0.0f, 1.0f);
    m_unk_48 = new CFpsParticleSizeAffector(200.0f, 200.0f, 0, 0.0f, 1.0f);
}

template<typename T> inline bool hIsSetRef(const T &a) { return a ? true : false; }

void CTargetableComponent::onEvent(const IEvent *event, const EventManager *)
{
    if (!m_unk_24)
        return;

    if (m_gameObject->IsDead()) {
        if (event->m_unk_4 != EV_BULLET_TRAVEL)
            return;
        const EvBulletTravel *travel = static_cast<const EvBulletTravel *>(event);
        CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(m_gameObject->GetComponent(COMPONENT_SOLDIER_AI));
        CGameObject *bulletObject = static_cast<CGameObject *>(travel->m_shooter);
        if (soldier && soldier->ShouldCheckHitFrom(bulletObject)) {
            TTarget target;
            if (CheckCollisionWithRay(Capsule(travel->m_from, travel->m_to, travel->m_radius), target, false, true))
                soldier->PushHitTaken(bulletObject);
        }
        return;
    }

    if (event->m_unk_4 != EV_BULLET_TRAVEL)
        return;

    const EvBulletTravel *travel = static_cast<const EvBulletTravel *>(event);
    CGameObject *shooter = static_cast<CGameObject *>(travel->m_unk_2C);
    CGameObject *bulletObject = static_cast<CGameObject *>(travel->m_shooter);
    CBulletComponent *bullet = NULL;
    if (bulletObject)
        bullet = static_cast<CBulletComponent *>(bulletObject->GetComponent(COMPONENT_BULLET));
    if (!bulletObject->m_unk_50)
        return;

    const bool isServer = MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsServer();
    if (!shooter->m_unk_CC)
        return;
    if (shooter->m_unk_CC->m_unk_8C <= 0 && !isServer)
        return;
    if (!IsTargetableBy(shooter))
        return;
    if (CLevel::GetLevel()->GetPlayer() == shooter) {
        if (!m_componentTargetable->m_unk_5)
            return;
    }

    TTarget target;
    bool isHit;
    if (!MpManager::GetInstance()->IsMultiplayerGame()) {
        const float radius = CLevel::GetLevel()->GetPlayer() != shooter ? travel->m_radius : travel->m_radius + PLAYER_EXTRA_RADIUS;
        isHit = CheckCollisionWithRay(Capsule(travel->m_from, travel->m_to, radius), target, false, false);
    } else if (isServer) {
        const int time = travel->m_unk_34;
        MpPlayer *player = MpManager::GetInstance()->GetMpPlayer(m_gameObject);
        if (player && time) {
            const glitch::core::vector3df pastPosition = player->GetPositionInTime(player->m_unk_5C, time - player->m_unk_4C);
            const glitch::core::vector3df position(m_gameObject->m_unk_58);
            if (time != -1) {
                m_gameObject->SetPosition(pastPosition);
                Update(0);
            }
            isHit = CheckCollisionWithRay(Capsule(travel->m_from, travel->m_to, travel->m_radius), target, false, false);
            m_gameObject->SetPosition(position);
        } else {
            isHit = CheckCollisionWithRay(Capsule(travel->m_from, travel->m_to, travel->m_radius), target, false, false);
        }
    } else {
        isHit = false;
    }

    CSoldierAIComponent *soldier = static_cast<CSoldierAIComponent *>(m_gameObject->GetComponent(COMPONENT_SOLDIER_AI));
    if (isHit) {
        float amount = (MpManager::GetInstance()->IsMultiplayerGame() ? target.m_unk_38 : target.m_unk_3C) * travel->m_unk_20;
        bool isFriendlyFire = false;
        if (soldier) {
            isFriendlyFire = !soldier->IsEnemy(bullet->GetSenderTeam());
            if (isFriendlyFire)
                amount = 0.0f;
        }

        CDamage damage(amount, travel->m_unk_24, 0, 0, travel->m_to - travel->m_from, 0);
        damage.m_gameObject = shooter;
        damage.m_unk_C = target.m_unk_48;
        damage.m_unk_8 = bullet ? bullet->GetWeaponType() : 0;

        if (!isFriendlyFire && soldier) {
            soldier->PushHitTaken(bulletObject);
            soldier->SetHitByExplosive(damage.m_unk_4 == DAMAGE_EXPLOSIVE);
            if (travel->m_unk_24 == DAMAGE_KNIFE)
                damage.m_unk_10 = bulletObject->m_unk_C0;
        }

        if (travel->m_unk_24 == DAMAGE_KNIFE) {
            const char *sounds[] = { "sfx_grenade_explosion_1", "sfx_grenade_explosion_2", "sfx_grenade_explosion_3", "sfx_grenade_explosion_4" };
            VoxSoundManager::GetInstance()->Play(sounds[random(0, 3)], m_gameObject->m_unk_58, 0, false);
        }

        if (damage.m_gameObject->m_unk_175 && soldier && !m_gameObject->IsDead() && !m_componentTargetable->m_unk_6)
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowHitIndicator(target.m_unk_8);

        if (!MpManager::GetInstance()->IsMultiplayerGame()) {
            m_gameObject->ReceiveDamage(damage);
            bullet->OnEnemyHit();
            if (CLevel::GetLevel()->GetPlayer() == shooter)
                CGameProgress::GetInstance()->m_trophyManager.OnHit();
        } else if (isServer) {
            bullet->OnEnemyHit();
            if (MpManager::GetInstance()->GetMpPlayer(m_gameObject)) {
                MpPlayer *attacker = MpManager::GetInstance()->GetMpPlayer(shooter);
                if (attacker) {
                    if (hIsSetRef(IsLocalPeer(attacker->m_unk_C))) {
                        damage.m_unk_0 *= attacker->GetDamageFactor();
                        damage.m_unk_8 = CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponID();
                    } else {
                        damage.m_unk_0 *= attacker->GetDamageFactor();
                        damage.m_unk_8 = attacker->GetRemotePlayerComponent()->GetCurrentWeaponId();
                    }
                    damage.m_unk_1C = attacker->m_unk_C;
                }
                if (MpManager::GetInstance()->MP_MatchStarted()) {
                    m_gameObject->ReceiveDamage(damage);
                    MpManager::GetInstance()->MP_ServerAddDamageMessage(m_gameObject, damage);
                }
            }
            if (IsLocalPeer(damage.m_unk_1C))
                CGameProgress::GetInstance()->m_trophyManager.OnHit();
        }

        {
            if (!isFriendlyFire && CLevel::GetLevel()->GetPlayer() != m_gameObject && !MpManager::GetInstance()->IsMultiplayerGame() && m_unk_27 &&
                !m_gameObject->IsDead()) {
                if (m_bloodParticlesPlayedAfterLastMissed <= 0 || !Application::GetInstance()->m_unk_AF) {
                    CGameObject *effectObject = CLevel::GetLevel()->GetElementByIndex(m_unk_30, true, false);
                    CEffectComponent *effect = static_cast<CEffectComponent *>(effectObject->GetComponent(COMPONENT_EFFECT));
                    if (effect) {
                        CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent();
                        ModifyEffectForLargerBlood(effect, damage.m_unk_4);
                        glitch::scene::ISceneNode *root = g_sceneManager->m_globalRootSceneNode;
                        root->addChild(effectObject->GetSceneNode());
                        effectObject->SetPosition(target.m_unk_8);
                        effect->SetVisible(true);
                        effect->Restart(false);
                        ++m_bloodParticlesPlayedAfterLastMissed;
                    }
                } else {
                    m_bloodParticlesPlayedAfterLastMissed = 0;
                }
            } else if (!isFriendlyFire && CLevel::GetLevel()->GetPlayer() != m_gameObject && !MpManager::GetInstance()->IsMultiplayerGame() &&
                       m_gameObject->IsDead()) {
                if (m_gameObject->GetComponent(COMPONENT_FRIEND) && m_componentTargetable->m_unk_6 &&
                    CLevel::GetLevel()->GetPlayer() == shooter)
                    CLevel::GetLevel()->RequestEndLevel(false);

                if (m_unk_26 && m_unk_34 < 0) {
                    CGameObject *effectObject = CLevel::GetLevel()->GetElementByIndex(m_unk_28, true, false);
                    CEffectComponent *effect = static_cast<CEffectComponent *>(effectObject->GetComponent(COMPONENT_EFFECT));
                    if (effect) {
                        CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent();
                        ModifyEffectForLargerBlood(effect, damage.m_unk_4);
                        if (m_sceneNode) {
                            m_sceneNode->addChild(effectObject->GetSceneNode());
                            const glitch::core::matrix4 transformation = m_sceneNode->getAbsoluteTransformation();
                            glitch::core::matrix4 inverse;
                            transformation.getInverse(inverse);
                            glitch::core::vector3df position = target.m_unk_8;
                            inverse.transformVect(position);
                            effectObject->SetPosition(position);
                        } else {
                            glitch::scene::ISceneNode *root = g_sceneManager->m_globalRootSceneNode;
                            root->addChild(effectObject->GetSceneNode());
                            effectObject->SetPosition(target.m_unk_8);
                        }
                        effect->SetVisible(true);
                        effect->Restart(false);
                    }
                    m_unk_34 = BLOOD_INTERVAL;
                }
            }
        }

        const EvBulletHit hit(static_cast<CGameObject *>(travel->m_shooter));
        GlobalEventManager::GetInstance()->raiseAsync(hit);

        CBulletComponent *hitBullet = static_cast<CBulletComponent *>(bulletObject->GetComponent(COMPONENT_BULLET));
        if (hitBullet)
            hitBullet->Remove();
    } else if (CLevel::GetLevel()->GetPlayer() != shooter && m_gameObject == CLevel::GetLevel()->GetPlayer() &&
               !MpManager::GetInstance()->IsMultiplayerGame()) {
        CBulletComponent *dodgedBullet =
            static_cast<CBulletComponent *>(static_cast<CGameObject *>(travel->m_shooter)->GetComponent(COMPONENT_BULLET));
        if (dodgedBullet && !dodgedBullet->HasDodgedThisBullet()) {
            float radius = travel->m_radius + PLAYER_EXTRA_RADIUS;
            radius += DODGE_RADIUS;
            if (CheckCollisionWithRay(Capsule(travel->m_from, travel->m_to, radius), target, false, false)) {
                CGameProgress::GetInstance()->m_trophyManager.OnDodgeBullet();
                dodgedBullet->SetBulletDodged(true);
            }
        }
    }
}

bool CTargetableComponent::IsTargetableBy(CGameObject *other)
{
    if (m_gameObject == other) {
        return false;
    }

    for (CGameObject *parent = reinterpret_cast<CGameObject *>(other->m_unk_48);
         parent != NULL;
         parent = reinterpret_cast<CGameObject *>(parent->m_unk_48)) {
        if (parent == m_gameObject) {
            return false;
        }
    }

    if (MpManager::GetInstance()->IsMultiplayerGame() && MpManager::GetInstance()->IsServer()) {
        MpPlayer *otherPlayer = MpManager::GetInstance()->GetMpPlayer(other);
        MpPlayer *selfPlayer = MpManager::GetInstance()->GetMpPlayer(m_gameObject);
        if (otherPlayer && selfPlayer &&
            MpManager::GetInstance()->IsTeamGame() &&
            !MpManager::GetInstance()->m_unk_24) {
            return otherPlayer->m_unk_18 != selfPlayer->m_unk_18;
        }
    }

    return true;
}

void CTargetableComponent::Init()
{
    if (!m_unk_C) {
        m_unk_24 = m_componentTargetable->m_unk_4;

        const int count = m_componentTargetable->m_unk_C.size();
        for (int i = 0; i < count; ++i) {
            if (m_componentTargetable->m_unk_C[i].m_unk_2C != m_unk_50)
                continue;

            if (m_componentTargetable->m_unk_C[i].m_unk_0 == 0.0f) {
                CCollisionBodySphere *sphere = new CCollisionBodySphere(m_componentTargetable->m_unk_C[i].m_unk_4);
                if (m_gameObject->GetSceneNode() && !m_componentTargetable->m_unk_C[i].m_unk_28.empty()) {
                    glitch::scene::ISceneNode *bone =
                        m_gameObject->GetSceneNode()->getSceneNodeFromName(m_componentTargetable->m_unk_C[i].m_unk_28.c_str());
                    if (bone)
                        sphere->SetParentNode(bone);
                } else {
                    sphere->m_unk_2C = m_componentTargetable->m_unk_C[i].m_unk_8;
                }
                sphere->m_unk_4 = m_componentTargetable->m_unk_C[i].m_unk_20;
                sphere->m_unk_8 = m_componentTargetable->m_unk_C[i].m_unk_24;
                sphere->Update(m_gameObject);
                m_unk_18.push_back(sphere);
            } else {
                CCollisionBodyCapsule *capsule = new CCollisionBodyCapsule(m_componentTargetable->m_unk_C[i].m_unk_4);
                if (m_gameObject->GetSceneNode() && !m_componentTargetable->m_unk_C[i].m_unk_28.empty()) {
                    glitch::scene::ISceneNode *bone =
                        m_gameObject->GetSceneNode()->getSceneNodeFromName(m_componentTargetable->m_unk_C[i].m_unk_28.c_str());
                    if (bone) {
                        capsule->SetParentNode(bone);
                        const float halfLength = m_componentTargetable->m_unk_C[i].m_unk_0 * 0.5f;
                        capsule->m_unk_2C = glitch::core::vector3df(-0.0f, -0.0f, -halfLength);
                        capsule->m_unk_38 = glitch::core::vector3df(0.0f, 0.0f, halfLength);
                    } else {
                        const float halfLength = m_componentTargetable->m_unk_C[i].m_unk_0 * 0.5f;
                        capsule->m_unk_2C = glitch::core::vector3df(-0.0f, -0.0f, -halfLength);
                        capsule->m_unk_38 = glitch::core::vector3df(0.0f, 0.0f, halfLength);
                        capsule->SetTransform(m_componentTargetable->m_unk_C[i].m_unk_8, m_componentTargetable->m_unk_C[i].m_unk_14);
                    }
                } else {
                    const float halfLength = m_componentTargetable->m_unk_C[i].m_unk_0 * 0.5f;
                    capsule->m_unk_2C = glitch::core::vector3df(-0.0f, -0.0f, -halfLength);
                    capsule->m_unk_38 = glitch::core::vector3df(0.0f, 0.0f, halfLength);
                    capsule->SetTransform(m_componentTargetable->m_unk_C[i].m_unk_8, m_componentTargetable->m_unk_C[i].m_unk_14);
                }
                capsule->m_capsule.m_unk_18 = m_componentTargetable->m_unk_C[i].m_unk_4;
                capsule->m_unk_4 = m_componentTargetable->m_unk_C[i].m_unk_20;
                capsule->m_unk_8 = m_componentTargetable->m_unk_C[i].m_unk_24;
                capsule->Update(m_gameObject);
                m_unk_18.push_back(capsule);
            }
        }
    }

    m_unk_C = true;
    m_gameObject->m_componentListenerArray.AddComponent(this);
    if (m_gameObject->m_healthComponent)
        m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);

    m_unk_25 = true;
    Enable(true);
    m_gameObject->attach(EV_BULLET_TRAVEL, this);
    CommonInit();
}

void CCollisionBodyCapsule::SetTransform(const glitch::core::vector3df &position, const glitch::core::vector3df &rotation)
{
    m_quaternion.set(rotation.X * glitch::core::DEGTORAD, rotation.Y * glitch::core::DEGTORAD, rotation.Z * glitch::core::DEGTORAD);
    glitch::core::matrix4 transformation = m_quaternion.getMatrix();
    transformation.M[12] = position.X;
    transformation.M[13] = position.Y;
    transformation.M[14] = position.Z;
    transformation.transformVect(m_unk_2C);
    transformation.transformVect(m_unk_38);
}

void CCollisionBodySphere::Update(CGameObject *gameObject)
{
    if (m_parentSceneNode) {
        m_capsule.m_unk_C = m_parentSceneNode->getAbsolutePosition();
        return;
    }

    glitch::core::quaternion rotation;
    gameObject->GetQuaternionRotation(rotation);
    const glitch::core::matrix4 transformation = rotation.getMatrix();

    glitch::core::vector3df center;
    transformation.transformVect(center, m_unk_2C);
    m_capsule.m_unk_C = center + m_capsule.m_unk_0 + gameObject->m_unk_58;
}

void CCollisionBodyCapsule::Update(CGameObject *gameObject)
{
    if (m_parentSceneNode) {
        const glitch::core::matrix4 &transformation = m_parentSceneNode->getAbsoluteTransformation();
        transformation.transformVect(m_capsule.m_unk_0, m_unk_2C);
        transformation.transformVect(m_capsule.m_unk_C, m_unk_38);
        return;
    }

    glitch::core::quaternion rotation;
    gameObject->GetQuaternionRotation(rotation);
    glitch::core::matrix4 transformation = rotation.getMatrix();

    const glitch::core::line3df line(m_unk_2C, m_unk_38);
    glitch::core::vector3df start;
    glitch::core::vector3df end;
    transformation.transformVect(start, line.start);
    transformation.transformVect(end, line.end);
    m_capsule.m_unk_0 = start + gameObject->m_unk_58;
    m_capsule.m_unk_C = end + gameObject->m_unk_58;
}

bool CTargetableComponent::CheckCollisionWithRay(const Capsule &ray, TTarget &target, bool acceptAll, bool acceptDead)
{
    if (!m_unk_24)
        return false;
    if (m_gameObject->IsDead() && !acceptDead)
        return false;

    if (!m_componentTargetable->m_unk_8) {
        glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);
        glitch::core::vector3df normal(0.0f, 0.0f, 0.0f);
        float bestFactor = 0.0f;
        float nearest = FLT_MAX;
        for (std::vector<CCollisionBody *>::iterator it = m_unk_18.begin(); it != m_unk_18.end(); ++it) {
            CCollisionBody *body = *it;
            if (body->CheckCollisionWithRay(ray, intersection, normal) || acceptAll) {
                const float factor = body->m_unk_4;
                const float distance = intersection.getDistanceFromSQ(normal);
                if (factor > bestFactor || (factor == bestFactor && distance < nearest)) {
                    const float rayDistance = intersection.getDistanceFromSQ(ray.m_unk_0);
                    bool isHead = false;
                    glitch::scene::ISceneNode *node = body->GetParentSceneNode();
                    if (node)
                        isHead = strcmp(node->getName(), "Bip01_Head") == 0;

                    target.m_unk_0 = m_gameObject;
                    target.m_unk_4 = rayDistance;
                    target.m_unk_8 = intersection;
                    target.m_unk_14 = intersection - m_gameObject->m_unk_58;
                    target.m_unk_20 = (*it)->GetCenter();
                    target.m_unk_2C = normal;
                    target.m_unk_40 = it - m_unk_18.begin();
                    target.m_unk_38 = body->m_unk_4;
                    target.m_unk_3C = body->m_unk_8;
                    target.m_unk_48 = isHead;
                    target.m_collisionBody = body;
                    bestFactor = factor;
                    nearest = distance;
                }
            }
        }
        return nearest != FLT_MAX;
    } else {
        CCollisionComponent *collision = static_cast<CCollisionComponent *>(m_gameObject->GetComponent(COMPONENT_COLLISION));
        glitch::core::vector3df start = ray.m_unk_0;
        glitch::core::vector3df end = ray.m_unk_C;

        float minX = glitch::core::min_(start.X, end.X);
        float maxX = glitch::core::max_(start.X, end.X);
        float minY = glitch::core::min_(start.Y, end.Y);
        float maxY = glitch::core::max_(start.Y, end.Y);
        float minZ = glitch::core::min_(start.Z, end.Z);
        float maxZ = glitch::core::max_(start.Z, end.Z);

        const glitch::core::line3df line(start, end);
        const glitch::core::vector3df direction = (end - start).normalize();
        const float rayLength = end.getDistanceFromSQ(start);
        glitch::core::vector3df intersection(0.0f, 0.0f, 0.0f);
        glitch::core::vector3df nearestPoint = end;
        bool found = false;

        float near, far;
        if (collision->m_unk_10.intersectsWithSegment(line, near, far)) {
            collision->SelectColTris(line, m_unk_38, false);

            float nearest = FLT_MAX;
            for (std::vector<int>::iterator it = m_unk_38.begin(); it != m_unk_38.end(); ++it) {
                const glitch::core::triangle3df &triangle = collision->m_unk_38[*it];
                if (minX > triangle.pointA.X && minX > triangle.pointB.X && minX > triangle.pointC.X)
                    continue;
                if (maxX < triangle.pointA.X && maxX < triangle.pointB.X && maxX < triangle.pointC.X)
                    continue;
                if (minY > triangle.pointA.Y && minY > triangle.pointB.Y && minY > triangle.pointC.Y)
                    continue;
                if (maxY < triangle.pointA.Y && maxY < triangle.pointB.Y && maxY < triangle.pointC.Y)
                    continue;
                if (minZ > triangle.pointA.Z && minZ > triangle.pointB.Z && minZ > triangle.pointC.Z)
                    continue;
                if (maxZ < triangle.pointA.Z && maxZ < triangle.pointB.Z && maxZ < triangle.pointC.Z)
                    continue;

                if (triangle.getIntersectionWithLine(start, direction, intersection)) {
                    const float distance = intersection.getDistanceFromSQ(start);
                    if (distance < rayLength && intersection.getDistanceFromSQ(nearestPoint) < rayLength && distance < nearest) {
                        minX = glitch::core::min_(start.X, intersection.X);
                        maxX = glitch::core::max_(start.X, intersection.X);
                        minY = glitch::core::min_(start.Y, intersection.Y);
                        maxY = glitch::core::max_(start.Y, intersection.Y);
                        minZ = glitch::core::min_(start.Z, intersection.Z);
                        maxZ = glitch::core::max_(start.Z, intersection.Z);
                        nearest = distance;
                        nearestPoint = intersection;
                        found = true;
                    }
                }
            }

            if (found) {
                const float rayDistance = nearestPoint.getDistanceFromSQ(ray.m_unk_0);
                target.m_unk_0 = m_gameObject;
                target.m_unk_4 = rayDistance;
                target.m_unk_8 = nearestPoint;
                target.m_unk_14 = nearestPoint - m_gameObject->m_unk_58;
                target.m_unk_20 = collision->m_unk_10.getCenter();
                target.m_unk_2C = nearestPoint;
                target.m_unk_40 = -1;
                target.m_unk_38 = 1.0f;
                target.m_unk_3C = 1.0f;
                target.m_unk_48 = 0;
                target.m_collisionBody = NULL;
            }
        }
        return found;
    }
}

void CTargetableComponent::ModifyEffectForLargerBlood(CEffectComponent *effect, int type)
{
    if (type == LARGE_BLOOD_TYPE) {
        if (!m_unk_4C) {
            effect->AddAffector(m_unk_44);
            m_unk_4C = true;
        }
    } else {
        if (m_unk_4C) {
            effect->RemoveAffector(m_unk_44);
            m_unk_4C = false;
        }
        if (CGameSettings::GetInstance()->m_unk_C && !m_unk_4D) {
            effect->AddAffector(m_unk_48);
            m_unk_4D = true;
            return;
        }
    }

    if (!CGameSettings::GetInstance()->m_unk_C && m_unk_4D) {
        effect->RemoveAffector(m_unk_48);
        m_unk_4D = false;
    }
}

void CTargetableComponent::Update(int delta)
{
    for (std::vector<CCollisionBody *>::iterator it = m_unk_18.begin();
         it != m_unk_18.end(); ++it) {
        CCollisionBody *body = *it;
        body->Update(m_gameObject);
    }

    m_unk_34 -= delta;
}

void CTargetableComponent::OnEvent(int event, const void *data)
{
    switch (event) {
    case EVENT_SIGHTED: {
        const EvGeneric sighted(EV_SIGHTED);
        GlobalEventManager::GetInstance()->raiseSync(sighted);
        break;
    }
    case EVENT_ATTRIBUTE: {
        const char *const *values = static_cast<const char *const *>(data);
        if (strcmp(values[0], "targetable") == 0) {
            if (strcmp(*reinterpret_cast<const char *const *>(values[1]), "enable") == 0)
                m_unk_24 = true;
            else if (strcmp(*reinterpret_cast<const char *const *>(values[1]), "disable") == 0)
                m_unk_24 = false;
        }
        break;
    }
    }
}

CTargetableComponent::CTargetableComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , IEventRecv()
    , m_componentTargetable(0)
    , m_unk_24(false)
    , m_unk_26(false)
    , m_unk_27(false)
    , m_unk_28(-1)
    , m_sceneNode(0)
    , m_unk_30(-1)
    , m_unk_34(-1)
    , m_unk_44(0)
    , m_unk_48(0)
    , m_unk_4C(false)
    , m_unk_4D(false)
    , m_unk_50(0)
{
    m_unk_38.reserve(0x32);
}

CTargetableComponent::~CTargetableComponent()
{
    if (m_unk_48) {
        m_unk_48->drop();
        m_unk_48 = 0;
    }
    if (m_unk_44) {
        m_unk_44->drop();
        m_unk_44 = 0;
    }

    for (std::vector<CCollisionBody *>::iterator it = m_unk_18.begin();
         it != m_unk_18.end(); ++it) {
        CCollisionBody *body = *it;
        if (body)
            delete body;
    }
    m_unk_18.clear();

    if (m_componentTargetable && m_componentTargetable != m_unk_8)
        delete m_componentTargetable;
}

void CTargetableComponent::ReInit()
{
    m_unk_24 = m_componentTargetable->m_unk_4;
    Enable(true);
    CommonInit();
}

void CTargetableComponent::CommonInit()
{
    if (!m_componentTargetable->m_unk_20.empty()) {
        m_unk_27 = true;
        m_unk_30 = CLevel::GetLevel()->GetPoolIndexForEffect(m_componentTargetable->m_unk_20.c_str());
    }

    if (!m_componentTargetable->m_unk_18.empty()) {
        m_unk_26 = true;
        m_unk_28 = CLevel::GetLevel()->GetPoolIndexForEffect(m_componentTargetable->m_unk_18.c_str());
        if (m_gameObject->GetSceneNode()) {
            m_sceneNode = const_cast<glitch::scene::ISceneNode *>(
                GetColladaNodeFromVisualScene(m_componentTargetable->m_unk_1C.c_str(), m_gameObject->GetSceneNode()));
        } else {
            m_sceneNode = NULL;
        }
    }

    m_unk_25 = m_componentTargetable->m_unk_5;
    m_unk_34 = -1;
    m_unk_4C = false;
}

bool CCollisionBodySphere::CheckCollisionWithRay(
    const Capsule &ray,
    glitch::core::vector3df &intersection,
    glitch::core::vector3df &normal) const
{
    const Sphere &sphere = reinterpret_cast<const Sphere &>(m_capsule.m_unk_C);
    return ray.TestSphereIntersection(sphere, intersection, normal);
}

bool CCollisionBodySphere::CheckCollisionWithFrustum(
    const glitch::scene::SViewFrustum &frustum,
    glitch::core::vector3df &intersection) const
{
    const Sphere &sphere = reinterpret_cast<const Sphere &>(m_capsule.m_unk_C);
    return sphere.TestFrustumIntersection(frustum, intersection);
}

CCollisionBodySphere::~CCollisionBodySphere()
{
}

CCollisionBodyCapsule::~CCollisionBodyCapsule()
{
}

bool CCollisionBodyCapsule::CheckCollisionWithRay(const Capsule &capsule, glitch::core::vector3df &vector3df2, glitch::core::vector3df &vector3df3) const
{
    return capsule.TestCapsuleIntersection(m_capsule, vector3df2, vector3df3);
}

bool CCollisionBodyCapsule::CheckCollisionWithFrustum(const glitch::scene::SViewFrustum &viewFrustum, glitch::core::vector3df &vector3df2) const
{
    return m_capsule.TestFrustumIntersection(viewFrustum, vector3df2);
}

bool CTargetableComponent::IsNonHumanEnemy() const
{
    return m_componentTargetable->m_unk_7;
}

unsigned char CTargetableComponent::IsTargetableForPlayer() const
{
    if (m_componentTargetable)
        return m_componentTargetable->m_unk_5;
    return 1;
}

bool CTargetableComponent::IsFriendly() const
{
    return m_componentTargetable->m_unk_6;
}

CCollisionBodyCapsule::CCollisionBodyCapsule(float radius)
{
    m_capsule.SetLine(glitch::core::line3df(glitch::core::vector3df(0.0f, 0.0f, 0.0f), glitch::core::vector3df(0.0f, 0.0f, 0.0f)));
    m_unk_2C.set(0.0f, 0.0f, 0.0f);
    m_unk_38.set(0.0f, 0.0f, 0.0f);
    m_quaternion.set(0.0f, 0.0f, 0.0f, 1.0f);
    m_capsule.m_unk_18 = radius;
    m_unk_54 = 361.0f;
}

CCollisionBodySphere::CCollisionBodySphere(float radius)
{
    m_capsule.SetLine(glitch::core::line3df(glitch::core::vector3df(0.0f, 0.0f, 0.0f), glitch::core::vector3df(0.0f, 0.0f, 0.0f)));
    m_unk_2C.set(0.0f, 0.0f, 0.0f);
    m_capsule.m_unk_18 = radius;
}

void CTargetableComponent::ReinitCollisionBodies(int, float)
{
}

int CTargetableComponent::GetType() const
{
    return 0x12;
}

void CTargetableComponent::ResetComponent()
{
}
