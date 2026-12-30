#include "glitch/ps/PSConstants.h"
#include "game/CDogFightComponent.h"
#include "game/CComponentDogFight.h"
#include "game/CComponentListenerArray.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CSoldierAIComponent.h"
#include "game/CWeaponManager.h"
#include "game/NPCAnimationComponent.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector3d.h"

bool CDogFightComponent::m_playFirstWinSound;

void CDogFightComponent::ResetComponent()
{
    SetState(0);
    m_playFirstWinSound = true;
}

void CDogFightComponent::OnEvent(int event, const void *data)
{
    if (event == 5)
    {
        if (!strcmp(*static_cast<const char * const *>(data), "LEAP_HIT"))
            SetState(2);
    }
}

CDogFightComponent::CDogFightComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_unk_14(0)
{
}

void CDogFightComponent::Load(CMemoryStream *stream)
{
    if (stream != NULL)
    {
        m_componentDogFight = new CComponentDogFight;
        m_componentDogFight->m_unk_4 = stream->ReadChar() != '\0';
    }
    else
    {
        m_componentDogFight = static_cast<CComponentDogFight *>(m_unk_8);
    }

    CComponentDogFight *m_pLocalTemplate = m_componentDogFight;
    if (m_pLocalTemplate == NULL)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 109,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/DogFightComponent.cpp");
}

void CDogFightComponent::Init()
{
    m_gameObject->m_npcAnimationComponent->m_unk_108.AddComponent(this);
    m_playFirstWinSound = true;
}

CDogFightComponent::~CDogFightComponent()
{
    if (m_componentDogFight != NULL && m_componentDogFight != m_unk_8)
        delete m_componentDogFight;
}

bool CDogFightComponent::MayStartLeap()
{
    if (m_unk_14 == 0)
    {
        CGameObject *player = CLevel::GetLevel()->GetPlayer();
        int playerState = CLevel::GetLevel()->GetPlayerComponent()->m_unk_180;
        if (playerState == 0 || playerState == 7)
        {
            CGameObject *object = m_gameObject;
            float deltaZ = player->m_unk_58.Z - object->m_unk_58.Z;
            float deltaY = player->m_unk_58.Y - object->m_unk_58.Y;
            float deltaX = player->m_unk_58.X - object->m_unk_58.X;
            float distance = __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);

            if (!(distance < 210.0f || distance > 240.0f))
            {
                float scale = 1.0f / distance;
                deltaX *= scale;
                deltaY *= scale;
                deltaZ *= scale;

                float facing = deltaX * object->m_unk_A8.X + deltaY * object->m_unk_A8.Y +
                               deltaZ * object->m_unk_A8.Z;
                if (!(facing < 0.75f))
                    return -deltaX * player->m_unk_A8.X - deltaY * player->m_unk_A8.Y -
                               deltaZ * player->m_unk_A8.Z >=
                           0.75f;
            }
        }
    }
    return false;
}

void CDogFightComponent::AdjustPositions()
{
    CGameObject *player = CLevel::GetLevel()->GetPlayer();
    CGameObject *object = m_gameObject;
    glitch::core::vector3df offset(8.0f, 125.0f, 0.0f);
    glitch::core::vector3df origin(0.0f, 0.0f, 0.0f);
    offset.rotateXYBy(player->m_unk_64.Z, origin);

    glitch::core::vector3df position(player->m_unk_58.X + offset.X,
                                     player->m_unk_58.Y + offset.Y,
                                     player->m_unk_58.Z + offset.Z);
    object->SetPosition(position);
    object->RotateYaw(player->m_unk_64.Z - object->m_unk_64.Z + 180.0f);
}

void CDogFightComponent::SetWeaponsVisible(bool visible)
{
    bool soldierVisible = visible && !m_gameObject->IsDead();
    static_cast<CSoldierAIComponent *>(m_gameObject->GetComponent(0x2d))
        ->SetWeaponVisisble(soldierVisible);
    CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(visible);
}

int CDogFightComponent::GetType() const
{
    return 11;
}
