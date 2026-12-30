#include "game/CTargetableComponent.h"
#include "game/CCollisionBodyCapsule.h"
#include "game/CCollisionBodySphere.h"
#include "game/CComponentTargetable.h"
#include "game/CContainerCapsule.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

static MpManager *GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

void CTargetableComponent::Init()
{
    if (!m_unk_C) {
        m_unk_24 = m_componentTargetable->m_unk_4;
        std::vector<CContainerCapsule> &capsules = m_componentTargetable->m_unk_C;

        for (int i = 0; i < static_cast<int>(capsules.size()); ++i) {
            CContainerCapsule &cap = capsules[i];
            if (cap.m_unk_2C != m_unk_50) {
                continue;
            }

            CCollisionBody *body = NULL;
            if (cap.m_unk_0 == 0.0f) {
                CCollisionBodySphere *sphere = new CCollisionBodySphere(cap.m_unk_4);
                glitch::scene::ISceneNode *rootNode = m_gameObject->GetSceneNode();
                if (rootNode && !cap.m_unk_28.empty()) {
                    glitch::scene::ISceneNode *bone =
                        rootNode->getSceneNodeFromName(cap.m_unk_28.c_str());
                    if (bone) {
                        sphere->SetParentNode(bone);
                    }
                } else {
                    sphere->m_unk_2C = cap.m_unk_8;
                    sphere->m_unk_30 = cap.m_unk_C;
                    sphere->m_unk_34 = cap.m_unk_10;
                }
                sphere->m_unk_4 = cap.m_unk_20;
                sphere->m_unk_8 = cap.m_unk_24;
                sphere->Update(m_gameObject);
                body = sphere;
            } else {
                CCollisionBodyCapsule *capsule = new CCollisionBodyCapsule(cap.m_unk_4);
                glitch::scene::ISceneNode *rootNode = m_gameObject->GetSceneNode();
                bool attached = false;
                if (rootNode && !cap.m_unk_28.empty()) {
                    glitch::scene::ISceneNode *bone =
                        rootNode->getSceneNodeFromName(cap.m_unk_28.c_str());
                    if (bone) {
                        capsule->SetParentNode(bone);
                        attached = true;
                    }
                }

                float halfLen = cap.m_unk_0 * 0.5f;
                capsule->m_unk_2C = -0.0f;
                capsule->m_unk_30 = -0.0f;
                capsule->m_unk_34 = -halfLen;
                capsule->m_unk_38 = 0.0f;
                capsule->m_unk_3C = 0.0f;
                capsule->m_unk_40 = halfLen;

                if (!attached) {
                    const glitch::core::vector3df &pos =
                        *reinterpret_cast<const glitch::core::vector3df *>(&cap.m_unk_8);
                    const glitch::core::vector3df &rot =
                        *reinterpret_cast<const glitch::core::vector3df *>(&cap.m_unk_14);
                    capsule->SetTransform(pos, rot);
                }

                capsule->m_capsule.m_unk_18 = cap.m_unk_4;
                capsule->m_unk_4 = cap.m_unk_20;
                capsule->m_unk_8 = cap.m_unk_24;
                capsule->Update(m_gameObject);
                body = capsule;
            }

            m_unk_18.push_back(body);
        }
    }

    m_unk_C = 1;
    m_gameObject->m_componentListenerArray.AddComponent(this);
    if (m_gameObject->m_healthComponent) {
        m_gameObject->m_healthComponent->m_unk_A0.AddComponent(this);
    }

    m_unk_25 = true;
    Enable(true);
    m_gameObject->attach(0x1c, this);
    CommonInit();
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

    if (GetMpManager()->IsMultiplayerGame() && GetMpManager()->IsServer()) {
        MpPlayer *otherPlayer = GetMpManager()->GetMpPlayer(other);
        MpPlayer *selfPlayer = GetMpManager()->GetMpPlayer(m_gameObject);
        if (otherPlayer && selfPlayer &&
            GetMpManager()->IsTeamGame() &&
            !GetMpManager()->m_unk_24) {
            return otherPlayer->m_unk_18 != selfPlayer->m_unk_18;
        }
    }

    return true;
}
