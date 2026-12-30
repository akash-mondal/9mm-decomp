#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CZone.h"
#include "game/GlobalEventManager.h"
#include "game/IComponent.h"
#include "game/CAnimationComponent.h"
#include "game/PlayerAnimationComponent.h"
#include "game/NPCAnimationComponent.h"
#include "game/CSoldierAIComponent.h"
#include "game/CEnemySpawnPointComponent.h"
#include "game/CMotionComponent.h"
#include "game/CTargetableComponent.h"
#include "game/CHealthComponent.h"
#include "game/CActorsCollisionComponent.h"
#include "game/CAwarenessComponent.h"
#include "game/CInteractiveComponent.h"
#include "game/CDebugDrawComponent.h"
#include "game/CDestroyableComponent.h"
#include "game/CAffectableComponent.h"
#include "game/Capsule.h"
#include "game/TTarget.h"
#include "game/CDamage.h"
#include "game/CMemoryStream.h"
#include "game/PostEffects.h"
#include "glitch/core/vector2d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/detail/IMaterialParameters.h"

extern GlobalEventManager **g_005146e0;

typedef glitch::video::detail::IMaterialParameters<
    glitch::video::CMaterial,
    glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> > CMaterialParameters;

bool CGameObject::IsDead() const
{
    if (m_destroyableComponent)
        return m_destroyableComponent->IsDestroyed();
    if (!m_healthComponent)
        return true;
    return m_healthComponent->m_unk_14 <= 0.0f;
}

float CGameObject::GetMaxHealth() const
{
    if (m_healthComponent)
        return m_healthComponent->GetMaxHealth();
    return 0.0f;
}

void CGameObject::ReceiveFlash(int flash)
{
    if (GetComponent(0x21))
        CLevel::GetLevel()->StartFlash(flash);
}

void CGameObject::ReceiveDamage(CDamage &damage)
{
    if (m_healthComponent)
        m_healthComponent->ReceiveDamage(damage);
    else if (m_destroyableComponent)
        m_destroyableComponent->ReceiveDamage(damage);
    if (m_affectableComponent)
        m_affectableComponent->GetHit();
}

void CGameObject::AddComponent(IComponent *component)
{
    if (!component) {
        printf("assert %s failed(%d) %s\n",
               "pComponent",
               0xa0,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObject.cpp");
    }

    m_unk_D4.push_back(component);
    switch (component->GetType()) {
    case 0x0c:
        m_animationComponent = static_cast<CAnimationComponent *>(component);
        break;
    case 0x0d:
        m_npcAnimationComponent = static_cast<NPCAnimationComponent *>(component);
        break;
    case 0x10:
        m_actorsCollisionComponent = static_cast<CActorsCollisionComponent *>(component);
        break;
    case 0x11:
        m_healthComponent = static_cast<CHealthComponent *>(component);
        break;
    case 0x12:
        m_targetableComponent = static_cast<CTargetableComponent *>(component);
        break;
    case 0x13:
        m_motionComponent = static_cast<CMotionComponent *>(component);
        break;
    case 0x15:
        m_awarenessComponent = static_cast<CAwarenessComponent *>(component);
        break;
    case 0x18:
        m_unk_10C = component;
        break;
    case 0x20:
        m_playerAnimationComponent = static_cast<PlayerAnimationComponent *>(component);
        break;
    case 0x21:
        m_unk_175 = true;
        break;
    case 0x24:
        m_debugDrawComponent = static_cast<CDebugDrawComponent *>(component);
        break;
    case 0x2a:
        m_interactiveComponent = static_cast<CInteractiveComponent *>(component);
        break;
    case 0x2c:
        m_unk_EC = static_cast<CSoldierAIComponent *>(component);
        break;
    case 0x2d:
        m_unk_F0 = static_cast<CSoldierAIComponent *>(component);
        m_unk_EC = static_cast<CSoldierAIComponent *>(component);
        break;
    case 0x2f:
        m_destroyableComponent = static_cast<CDestroyableComponent *>(component);
        break;
    case 0x34:
        m_unk_118 = component;
        break;
    case 0x35:
        m_affectableComponent = static_cast<CAffectableComponent *>(component);
        break;
    case 0x3b:
        m_enemySpawnPointComponent = static_cast<CEnemySpawnPointComponent *>(component);
        break;
    }
}

void CGameObject::OnReceiverAttached(unsigned int eventId, bool attached)
{
    if (!attached)
        return;

    EventManager *manager = m_unk_CC;
    if (!manager || m_unk_175) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n",
                   "0 != Singleton",
                   0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        manager = *g_005146e0;
    }
    manager->attach(eventId, static_cast<IEventRecv *>(this));
}

void CGameObject::SetVisible(bool visible)
{
    if (m_unk_1E4) {
        m_unk_CC->SetBatchVisibility(m_unk_1E8, visible);
    } else if (m_sceneNode) {
        m_sceneNode->setVisible(visible);
    }

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        (*it)->SetVisible(visible);
    }
    m_isVisible = visible;
}

void CGameObject::Draw()
{
    if (!m_unk_13C)
        return;

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        IComponent *component = *it;
        if (component->m_unk_D)
            component->RenderDebug();
    }
    if (m_debugDrawComponent)
        m_debugDrawComponent->Draw();
}

void CGameObject::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_13C);
    stream->Write(m_unk_58);
    stream->Write(m_unk_64);
    stream->Write(m_scale);
    stream->Write(m_unk_CC->m_unk_44);
    stream->Write(static_cast<short>(m_unk_D4.size()));

    for (std::vector<IComponent *>::iterator it = m_unk_D4.begin();
         it != m_unk_D4.end();
         ++it) {
        IComponent *component = *it;
        stream->Write(component->GetType());
        stream->WriteBlockStart();
        component->SaveSave(stream);
        stream->WriteBlockEnd();
    }
}

bool CGameObject::CheckCollisionWithRay(const Capsule &capsule, TTarget &target, bool flag) const
{
    if (m_targetableComponent && m_targetableComponent->m_unk_24)
        return m_targetableComponent->CheckCollisionWithRay(capsule, target, flag, false);
    return false;
}

void CGameObject::SetMaterialsParamf(int materialIndex, const char *name, float value)
{
    if (!name)
        return;

    for (std::vector<TMaterialNode>::iterator node = m_unk_1F4.begin();
         node != m_unk_1F4.end();
         ++node) {
        for (std::vector<std::vector<TMaterialPack> >::iterator materialList = node->m_unk_C.begin();
             materialList != node->m_unk_C.end();
             ++materialList) {
            TMaterialPack &pack = (*materialList)[materialIndex];
            unsigned short parameterId = pack.m_unk_0->m_unk_4->getParameterID(name, 0);
            if (parameterId != 0xffff) {
                reinterpret_cast<CMaterialParameters *>(pack.m_unk_0.get())->setParameterCvt(parameterId, 0, value);
            }
        }
    }
}

bool CGameObject::SetMaterialParamsFromRTT(boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    unsigned short screenTextureId = material.get()->m_unk_4.get()->getParameterID("ScreenTexture", 0);
    if (!CLevel::GetLevel()->m_postEffects)
        return false;
    if (screenTextureId == 0xffff)
        return false;

    boost::intrusive_ptr<glitch::video::ITexture> screenTexture =
        CLevel::GetLevel()->m_postEffects->m_unk_50;
    reinterpret_cast<CMaterialParameters *>(material.get())->setParameter(screenTextureId, 0, screenTexture);

    unsigned short sizeId = material.get()->m_unk_4.get()->getParameterID("size", 0);
    if (sizeId != 0xffff) {
        PostEffects *postEffects = CLevel::GetLevel()->m_postEffects;
        glitch::core::vector2df size(
            postEffects->m_unk_88.X * 2.0f,
            postEffects->m_unk_88.Y * 2.0f);
        reinterpret_cast<CMaterialParameters *>(material.get())->setParameter(sizeId, 0, size);
    }
    return true;
}

void CGameObject::OnReceiverDetached(unsigned int eventId, bool detached)
{
    if (!detached)
        return;

    EventManager *manager = m_unk_CC;
    if (!manager || m_unk_175) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n",
                   "0 != Singleton",
                   0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        manager = *g_005146e0;
    }
    manager->detach(eventId, static_cast<IEventRecv *>(this));
}

void CGameObject::DetachEventsFromGlobalEventManager()
{
    if (m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv *> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end();
         ++it) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n",
                   "0 != Singleton",
                   0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*g_005146e0)->detach(it->first, static_cast<IEventRecv *>(this));
    }
}
