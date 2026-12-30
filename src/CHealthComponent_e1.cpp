#include "game/CHealthComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CContainerAnimation.h"
#include "game/CContainerAnimation__.h"
#include "game/CComponentHealth.h"
#include "game/CItemsDroppableComponent.h"

struct CSoldierAIComponent : IComponent {
    void DropBloodStain();
};

extern char g_00521ae8[];

void CHealthComponent::ResetComponent()
{
}

int CHealthComponent::GetType() const
{
    return 0x11;
}

void CHealthComponent::SetImmortal(bool immortal)
{
    m_immortal = immortal;
}

void CHealthComponent::SaveLoad(CMemoryStream *stream)
{
    bool isDead;

    stream->Read(isDead);
    stream->Read(m_immortal);
    stream->Read(m_unk_14);

    if (isDead) {
        m_unk_14 = 0.0f;
        m_unk_18 = 3;
    }

    if (m_gameObject->m_unk_175) {
        float maxHealth = m_gameObject->GetMaxHealth();
        m_gameObject->SetHealth(maxHealth);
    }
}

void CHealthComponent::Update(int delta)
{
    if (m_unk_1C >= 0)
        m_unk_1C -= delta;

    if (m_unk_DC >= 0) {
        int texFactorTimer = m_unk_DC - delta;
        m_unk_DC = texFactorTimer;
        m_gameObject->SetMaterialsParamf(
            m_unk_D8, "TexFactorY",
            static_cast<float>(texFactorTimer) * -0.004f + 0.5f);
        if (m_unk_DC < 0)
            m_gameObject->SwitchMaterials(0);
    }

    if (m_unk_E4 < 0)
        return;

    m_unk_E4 -= delta;
    m_gameObject->SetMaterialsParamf(
        m_unk_E0, "BlendFactor",
        static_cast<float>(m_unk_E4) * -0.00033333333f + 0.3f);
    if (m_unk_E4 < 0)
        m_gameObject->SetVisible(false);
}

void CHealthComponent::DropBloodStain() const
{
    CSoldierAIComponent *soldierAI =
        static_cast<CSoldierAIComponent *>(m_gameObject->GetComponent(0x2d));
    if (soldierAI != NULL)
        soldierAI->DropBloodStain();
}

void CHealthComponent::DropAnyItems() const
{
    CItemsDroppableComponent *items =
        static_cast<CItemsDroppableComponent *>(m_gameObject->GetComponent(0x37));
    if (items != NULL)
        items->DropItems();
}

CHealthComponent::~CHealthComponent()
{
    if (m_componentHealth != NULL && m_componentHealth != m_unk_8)
        delete m_componentHealth;
}

bool CHealthComponent::IsObjectDead(void *object)
{
    if (object == NULL)
        return true;

    return static_cast<CHealthComponent *>(object)->m_unk_14 <= 0.0f;
}

void CHealthComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(m_unk_14 <= 0.0f);
    stream->Write(m_immortal);
    stream->Write(m_unk_14);
}

void CHealthComponent::ReInit()
{
    int firstCount;
    int secondCount;

    if (m_gameObject->m_animationComponent != NULL) {
        firstCount = m_componentHealth->m_unk_10.end() -
            m_componentHealth->m_unk_10.begin();
        m_unk_20.resize(firstCount);
        for (int i = 0; i != firstCount; ++i) {
            m_unk_20[i] = m_gameObject->m_animationComponent->GetAnimnationIdFromName(
                m_componentHealth->m_unk_10[i].m_unk_0.c_str());
        }

        secondCount = m_componentHealth->m_unk_28.end() -
            m_componentHealth->m_unk_28.begin();
        m_unk_2C.resize(secondCount);
        for (int i = 0; i != secondCount; ++i) {
            m_unk_2C[i] = m_gameObject->m_animationComponent->GetAnimnationIdFromName(
                m_componentHealth->m_unk_28[i].m_unk_0.c_str());
        }

        m_unk_1C = -1;
    }
}

CHealthComponent::CHealthComponent(CGameObject *gameObject)
    : IComponent(gameObject),
      m_componentHealth(NULL),
      m_unk_14(0.0f),
      m_unk_18(0),
      m_unk_D8(-1),
      m_unk_DC(-1),
      m_unk_E0(-1),
      m_unk_E4(-1)
{
    m_immortal = false;
    *reinterpret_cast<void **>(this) = &g_00521ae8;
}
