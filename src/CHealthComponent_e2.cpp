#include "game/CHealthComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CComponentHealth.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/MpManager.h"

bool CHealthComponent::CanBeParalyzed()
{
    return false;
}

void CHealthComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentHealth = new CComponentHealth();
        m_componentHealth->Load(stream);
    } else {
        m_componentHealth = static_cast<CComponentHealth *>(m_unk_8);
    }

    if (m_componentHealth == 0)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 95,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/HealthComponent.cpp");
}

void CHealthComponent::Init()
{
    m_unk_14 = m_componentHealth->m_unk_4 * GetHealthModifier();
    m_unk_18 = 0;
    m_unk_D4 = 0.0f;
    m_immortal = m_componentHealth->m_unk_8;

    if (m_unk_D8 == -1)
        m_unk_D8 = m_gameObject->AddMaterialToAllNodes(m_componentHealth->m_unk_34.c_str(),
                                                       m_componentHealth->m_unk_38.c_str());
    if (m_unk_E0 == -1)
        m_unk_E0 = m_gameObject->AddMaterialToAllNodes(m_componentHealth->m_unk_3C.c_str(),
                                                       m_componentHealth->m_unk_40.c_str());

    ReInit();
}

float CHealthComponent::GetMaxHealth() const
{
    return m_componentHealth->m_unk_4 * GetHealthModifier();
}

float CHealthComponent::GetHealthModifier() const
{
    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsMultiplayerGame() ||
        (!m_gameObject->m_unk_175 && m_gameObject->GetComponent(0x2D) == 0))
        return 1.0f;

    if (CGameSettings::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
               "../../src/GameSettings.h");

    int mode = CGameSettings::Singleton->m_unk_58;
    switch (mode) {
    case 1:
        if (m_gameObject->m_unk_175)
            return 0.93f;
        return 1.03f;
    case 2:
        if (m_gameObject->m_unk_175)
            return 0.89f;
        return 1.06f;
    case 3:
        if (m_gameObject->m_unk_175)
            return 0.6f;
        return 1.8f;
    }
    return 1.0f;
}

void CHealthComponent::OnEvent(int event, const void *)
{
    if (event == 0)
        OnAnimationFinished();
}

void CHealthComponent::OnAnimationFinished()
{
    if (m_unk_18 == 1) {
        for (int i = 0; i < m_unk_38.m_unk_30; ++i)
            m_unk_38.pad_0[i]->OnEvent(8, 0);
        m_unk_18 = 0;
    } else if (m_unk_18 == 2) {
        for (int i = 0; i < m_unk_A0.m_unk_30; ++i)
            m_unk_A0.pad_0[i]->OnEvent(11, 0);
        m_unk_18 = 3;
    }

    m_gameObject->m_animationComponent->m_unk_170.RemoveComponent(this);
}
