#include "glitch/ps/PSConstants.h"

#include "game/CPlayerObjectiveComponent.h"

#include "Menus/HudState.h"

#include "game/CComponentPlayerObjective.h"

#include "game/CGameObject.h"

#include "game/CLevel.h"

#include "game/CMemoryStream.h"

#include "game/FlashManager.h"

#include "game/HudRadar.h"

#include "game/PlayerComponent.h"

#include "glitch/core/vector3d.h"

#include <cstdio>

void CPlayerObjectiveComponent::ReInit()
{
    Init();
}

void CPlayerObjectiveComponent::ResetComponent()
{
    Init();
}

void CPlayerObjectiveComponent::SetAsCurrentObjective()
{
    if (!FlashManager::GetInstance()->GetHud())
        return;

    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->
        SetTargetObjective(m_gameObject->m_unk_58);

    int objectiveId = m_gameObject->m_unk_54;
    CLevel::GetLevel()->GetPlayerComponent()->m_unk_484 = objectiveId;

    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->GetRadar()->ShowObjective(true);
    m_unk_14 = true;
}

void CPlayerObjectiveComponent::Init()
{
    m_unk_15 = false;
    if (m_componentPlayerObjective->m_unk_4)
        SetAsCurrentObjective();
}

bool CPlayerObjectiveComponent::PlayerIsInObjectiveRadius() const
{
    CGameObject *owner = m_gameObject;
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    const glitch::core::vector3df &playerPosition = player->m_unk_58;
    const glitch::core::vector3df &objectPosition = owner->m_unk_58;

    float deltaZ = playerPosition.Z - objectPosition.Z;
    float deltaY = playerPosition.Y - objectPosition.Y;
    float deltaX = playerPosition.X - objectPosition.X;
    return __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ) <=
           m_componentPlayerObjective->m_unk_C;
}

void CPlayerObjectiveComponent::Update(int)
{
    if (m_unk_15 || !m_unk_14)
        return;

    if (!(m_componentPlayerObjective->m_unk_8 > 0 || !PlayerIsInObjectiveRadius())) {
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->
            GetRadar()->ShowObjective(false);
        m_unk_14 = false;
        return;
    }

    if (!(m_unk_14 && m_componentPlayerObjective->m_unk_8 > 0))
        return;

    if (!PlayerIsInObjectiveRadius())
        return;

    CGameObject *objectiveObject =
        CLevel::GetLevel()->FindObject(m_componentPlayerObjective->m_unk_8);
    if (!objectiveObject)
        return;

    CPlayerObjectiveComponent *objective =
        static_cast<CPlayerObjectiveComponent *>(objectiveObject->GetComponent(8));
    if (!objective)
        return;

    objective->SetAsCurrentObjective();
    m_unk_14 = false;
}

void CPlayerObjectiveComponent::SaveLoad(CMemoryStream *stream)
{
    m_unk_15 = stream->ReadBool();
    m_unk_14 = stream->ReadBool();
    if (m_unk_14)
        SetAsCurrentObjective();
}

void CPlayerObjectiveComponent::SaveSave(CMemoryStream *stream)
{
    stream->WriteBool(m_unk_15);
    stream->WriteBool(m_unk_14);
}

CPlayerObjectiveComponent::~CPlayerObjectiveComponent()
{
    if (m_componentPlayerObjective && m_componentPlayerObjective != m_unk_8) {
        delete m_componentPlayerObjective;
        m_componentPlayerObjective = 0;
    }
}

void CPlayerObjectiveComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentPlayerObjective = new CComponentPlayerObjective;
        m_componentPlayerObjective->Load(stream);
    } else {
        m_componentPlayerObjective = static_cast<CComponentPlayerObjective *>(m_unk_8);
    }

    if (!m_componentPlayerObjective) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 49,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/PlayerObjectiveComponent.cpp");
    }
}

CPlayerObjectiveComponent::CPlayerObjectiveComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_14(false), m_unk_15(false)
{
}

int CPlayerObjectiveComponent::GetType() const
{
    return 8;
}

// place unknown

void CPlayerObjectiveComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}
