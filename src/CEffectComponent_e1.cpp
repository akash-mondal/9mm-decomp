#include "game/CEffectComponent.h"
#include "game/CComponentBuiltinEffect.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/IFpsParticleSystemSceneNode.h"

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
