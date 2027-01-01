#include "game/CComponentBuiltinEffect.h"
#include "game/CMemoryStream.h"
#include "game/CEffectComponent.h"
#include "game/CEffectsManager.h"
#include "game/CFpsParticleSystemSceneNode.h"
#include "game/CGameObject.h"
#include "game/CZone.h"
#include "game/CZoneSceneNode.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "game/IFpsParticleSystemSceneNode.h"

extern C9mmSceneManager *g_sceneManager;

DEFINED_IN_HEADER(CComponentBuiltinEffect::~CComponentBuiltinEffect() {})

CEffectComponent::CEffectComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}

void CEffectComponent::ResetComponent()
{
    SetVisible(true);
}

void CEffectComponent::ReInit()
{
}

void CEffectComponent::OnEvent(int, const void *)
{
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

void CEffectComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(IsAlive());
}

void CEffectComponent::Update(int)
{
    if (!IsAlive()) {
        m_gameObject->ReqInvalidate();
    }
}

void CEffectComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentBuiltinEffect = new CComponentBuiltinEffect();
        m_componentBuiltinEffect->Load(stream);
    } else {
        m_componentBuiltinEffect = static_cast<CComponentBuiltinEffect *>(m_unk_8);
    }
    m_unk_20 = m_componentBuiltinEffect->m_unk_4;
}

void CEffectComponent::AddAffector(IFpsParticleAffector *affector)
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->addAffector(affector);
    }
}

void CEffectComponent::SetVisible(bool visible)
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->setVisible(visible);
    }
}

void CEffectComponent::UnLoop()
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->setRestartTimeMin(-1);
        m_unk_14[i]->setRestartTimeMax(-1);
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

void CEffectComponent::RemoveAffector(IFpsParticleAffector *affector)
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->removeAffector(affector);
    }
}

void CEffectComponent::Restart(bool immediately)
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->Restart(immediately);
        if (m_unk_20 != "blood" && m_unk_20 != "bloody_blood")
            m_unk_14[i]->removeAllSizeAffectors();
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
            m_gameObject->GetSceneNode()->grab();
            if (m_gameObject->m_unk_CC != 0) {
                CZoneSceneNode *zoneNode = m_gameObject->m_unk_CC->m_zoneSceneNode;
                zoneNode->addChild(m_gameObject->GetSceneNode());
            }
        }

        m_gameObject->GetSceneNode()->addChild(node);
        node->Init();
        node->Deserialize(stream);
        node->setVisible(true);
        m_unk_14.push_back(node);
    }
}

void CEffectComponent::Init()
{
    if (!m_unk_C) {
        CMemoryStream *stream = CEffectsManager::GetInstance()->GetEffectStream(m_unk_20.c_str());
        if (stream) {
            Deserialize(*stream);

            if (m_gameObject->m_unk_CC) {
                CGameObject *parent = m_gameObject->m_unk_CC->FindObject(m_componentBuiltinEffect->m_unk_8);
                if (parent && parent->GetSceneNode()) {
                    glitch::scene::ISceneNode *parentNode = parent->GetSceneNode();
                    if (m_componentBuiltinEffect->m_unk_C.length() != 0) {
                        glitch::scene::ISceneNode *bone =
                            parent->GetSceneNode()->getSceneNodeFromName(m_componentBuiltinEffect->m_unk_C.c_str());
                        if (bone)
                            parentNode = bone;
                    }
                    if (parentNode)
                        parentNode->addChild(m_gameObject->GetSceneNode());
                }
            }
        }
    }

    if (m_componentBuiltinEffect->m_unk_10) {
        SetVisible(true);
        Restart(false);
    } else {
        SetVisible(false);
    }
    m_unk_C = true;
}

CEffectComponent::~CEffectComponent()
{
    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        m_unk_14[i]->remove();
        m_unk_14[i]->drop();
    }
    m_unk_14.clear();

    if (m_componentBuiltinEffect && m_componentBuiltinEffect != m_unk_8)
        delete m_componentBuiltinEffect;
}

int CEffectComponent::GetType() const
{
    return 0x47;
}

CComponentBuiltinEffect::CComponentBuiltinEffect()
{
}

void CComponentBuiltinEffect::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
    m_unk_10 = stream->ReadChar() != '\0';
}
