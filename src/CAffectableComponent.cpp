#include "glitch/ps/PSConstants.h"
#include "game/CComponentAffectable.h"
#include "functions.h"
#include "globals.h"
#include "game/CAffectableComponent.h"
#include "game/CGameObject.h"
#include "game/CMemoryStream.h"
#include "game/CSoldierAIComponent.h"
#include "game/CZone.h"



DEFINED_IN_HEADER(CComponentAffectable::~CComponentAffectable() {})

void CAffectableComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CAffectableComponent::GetType() const
{
    return 0x35;
}

void CAffectableComponent::GetHit()
{
    std::vector<CGameObject *>::iterator it = m_gameObject->m_unk_CC->m_unk_54.begin();
    CSoldierAIComponent *soldier;
    for (; m_gameObject->m_unk_CC->m_unk_54.end() != it; ++it) {
        soldier = static_cast<CSoldierAIComponent *>((*it)->GetComponent(0x2d));
        CSoldierAIComponent* tmp0 = soldier;
        if (tmp0 != NULL && ((*it)->m_unk_58 - m_gameObject->m_unk_58).getLength() <= m_componentAffectable->m_unk_4) soldier->m_unk_84 = true;
    }
}

void CAffectableComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentAffectable = new CComponentAffectable();
        m_componentAffectable->m_unk_4 = stream->ReadFloat();
    } else {
        m_componentAffectable = static_cast<CComponentAffectable *>(m_unk_8);
    }

    if (m_componentAffectable == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/AffectableComponent.cpp");
    }
}

CAffectableComponent::~CAffectableComponent()
{
    if (m_componentAffectable != 0 && m_componentAffectable != m_unk_8) {
        delete m_componentAffectable;
        m_componentAffectable = 0;
    }
}

void CAffectableComponent::Update(int)
{
}

void CAffectableComponent::ResetComponent()
{
    Init();
}

void CAffectableComponent::ReInit()
{
    Init();
}

void CAffectableComponent::Init()
{
}

// place unknown
CAffectableComponent::CAffectableComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}
