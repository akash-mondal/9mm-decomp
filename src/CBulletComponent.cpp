#include "game/CComponentBullet.h"
#include "game/CContainerSurface.h"
#include "game/CMemoryStream.h"
#include "game/EvBulletTravel.h"
#include "game/CBulletComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/CSoldierAIComponent.h"
#include "glitch/core/quaternion.h"

inline CComponentBullet::~CComponentBullet()
{
}

void CComponentBullet::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadInt();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
    m_unk_14 = stream->ReadInt();
    m_unk_18 = stream->ReadInt();

    int count = stream->ReadInt();
    m_unk_1C.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_1C.push_back(CContainerSurface());
        m_unk_1C.back().m_unk_0 = stream->ReadInt();
    }

    m_unk_28 = stream->ReadInt();
    m_unk_2C = stream->ReadInt();
    m_unk_30 = stream->ReadInt();
    m_unk_34 = stream->ReadFloat();
    m_unk_38 = stream->ReadFloat();
    m_unk_3C = stream->ReadChar() != '\0';
}

CComponentBullet::CComponentBullet()
{
}

int EvBulletTravel::GetSize() const
{
    return 0x38;
}

void CBulletComponent::OnEnemyHit()
{
    ApplySplashDamage();
    int number = m_componentBullet->m_unk_2C;
    if (number >= 1) {
        CGameObject *gameObject = CLevel::GetLevel()->GetElementById(number, 1, 0);
        if (gameObject) {
            TriggerExplosion(gameObject);
        }
    }
}

int CBulletComponent::GetSenderTeam() const
{
    if (!m_unk_74) {
        return -1;
    }
    CSoldierAIComponent *soldierAIComponent = static_cast<CSoldierAIComponent *>(m_unk_74->GetComponent(0x2d));
    if (soldierAIComponent) {
        return soldierAIComponent->GetTeam();
    }
    return 0;
}

void CBulletComponent::SetBulletDodged(bool value)
{
    m_hasDodgedThisBullet = value;
}

bool CBulletComponent::HasDodgedThisBullet()
{
    return m_hasDodgedThisBullet;
}

int CBulletComponent::GetWeaponType()
{
    return m_weaponType;
}

void CBulletComponent::Init()
{
    ReInit();
}

int CBulletComponent::GetType() const
{
    return 0x1a;
}

glitch::core::quaternion &glitch::core::quaternion::fromAngleAxis(float value, const glitch::core::vector3df &vector3df2)
{
    value = 0.5f * value;
    float amount = sinf(value);
    W = cosf(value);
    X = amount * vector3df2.X;
    Y = amount * vector3df2.Y;
    Z = amount * vector3df2.Z;
    return *this;
}
