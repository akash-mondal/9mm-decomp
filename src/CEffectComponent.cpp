#include "game/CComponentBuiltinEffect.h"
#include "game/CMemoryStream.h"
#include "game/CEffectComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/CFpsParticleSystemSceneNode.h"
#include "game/CGameObject.h"
#include "game/CZone.h"
#include "game/CZoneSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "game/IFpsParticleSystemSceneNode.h"

DEFINED_IN_HEADER(CComponentBuiltinEffect::~CComponentBuiltinEffect() {})
extern C9mmSceneManager *g_sceneManager;

void CComponentBuiltinEffect::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadChar() != '\0';
}

CComponentBuiltinEffect::CComponentBuiltinEffect()
{
}

int CEffectComponent::GetType() const
{
    return 0x47;
}

void CEffectComponent::Deserialize(CMemoryStream &stream)
{
    glitch::core::stringc name;
    stream.ReadString(name);
    if (m_unk_20.compare(name) != 0) {
        printf("assert %s failed(%d) %s\n", "m_effectName == name", 0xfe,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/EffectComponent.cpp");
    }

    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->remove();
        m_unk_14[i]->drop();
    }
    m_unk_14.clear();

    const int effectCount = stream.ReadInt();
    for (int i = 0; i != effectCount; ++i) {
        const glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
        const glitch::core::vector3df rotation(0.0f, 0.0f, 0.0f);
        const glitch::core::vector3df scale(1.0f, 1.0f, 1.0f);

        CFpsParticleSystemSceneNode *node =
            new CFpsParticleSystemSceneNode(true, -1, position, rotation, scale);

        if (m_gameObject->GetSceneNode() == 0) {
            glitch::scene::ISceneNode *emptyNode = g_sceneManager->addSceneNode("empty", 0);
            g_sceneManager->m_globalRootSceneNode->addChild(emptyNode);
            m_gameObject->SetNode(emptyNode);
            glitch::intrusive_ptr_add_ref(m_gameObject->GetSceneNode());
            if (m_gameObject->m_unk_CC != 0) {
                m_gameObject->m_unk_CC->m_zoneSceneNode->addChild(m_gameObject->GetSceneNode());
            }
        }

        m_gameObject->GetSceneNode()->addChild(node);
        node->Init();
        node->Deserialize(stream);
        node->setVisible(true);
        m_unk_14.push_back(node);
    }
}

void CEffectComponent::SaveLoad(CMemoryStream *memoryStream)
{
    bool ok;
    memoryStream->Read(*&ok);
    if (ok) {
        SetVisible(1);
        Restart(0);
    } else {
        SetVisible(0);
    }
}

void CEffectComponent::RemoveAffector(IFpsParticleAffector *affector)
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->removeAffector(affector);
    }
}

void CEffectComponent::Loop(int duration)
{
    int restartTimeMin = (duration * 3) / 4;
    int restartTimeMax = (duration * 5) / 4;
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->setRestartTimeMin(restartTimeMin);
        m_unk_14[i]->setRestartTimeMax(restartTimeMax);
    }
}

void CEffectComponent::UnLoop()
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->setRestartTimeMin(-1);
        m_unk_14[i]->setRestartTimeMax(-1);
    }
}

void CEffectComponent::SetVisible(bool visible)
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->setVisible(visible);
    }
}

void CEffectComponent::AddAffector(IFpsParticleAffector *affector)
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->addAffector(affector);
    }
}

void CEffectComponent::Update(int)
{
    if (!IsAlive()) {
        m_gameObject->ReqInvalidate();
    }
}

void CEffectComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(IsAlive());
}

bool CEffectComponent::IsAlive()
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        if (!m_unk_14[i]->IsEnded()) {
            return true;
        }
    }

    return false;
}

void CEffectComponent::OnEvent(int, const void *)
{
}

void CEffectComponent::ReInit()
{
}

void CEffectComponent::ResetComponent()
{
    SetVisible(true);
}

CEffectComponent::CEffectComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}
