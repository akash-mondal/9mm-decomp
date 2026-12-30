#include "glitch/ps/PSConstants.h"
#include "game/CWeaponComponent.h"
#include "game/Application.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CComponentWeapon.h"
#include "game/CLevel.h"
#include "glitch/scene/ISceneNode.h"

float getRand(float, float);

static inline bool BothNonEmpty(const glitch::core::stringc &first, const glitch::core::stringc &second)
{
    return !first.empty() && !second.empty();
}

static inline bool UseDefaultShell(const CWeaponComponent *component)
{
    return component->m_unk_79 || !component->m_componentWeapon->m_unk_C || component->m_unk_7A;
}

void CWeaponComponent::ResetComponent()
{
    Init();
}

void CWeaponComponent::SetVisible(bool visible)
{
    if (m_unk_34)
        m_unk_34->setVisible(visible);
    if (m_unk_38 && !m_unk_7A)
        m_unk_38->setVisible(visible);
}

void CWeaponComponent::ShowLeftWeapon(bool show)
{
    m_unk_7A = !show;
    if (m_unk_38)
        m_unk_38->setVisible(show);
}

int CWeaponComponent::GetWeaponID() const
{
    return IComponent::m_gameObject->m_unk_7C;
}

int CWeaponComponent::GetFireRate(bool premium) const
{
    if (premium)
        return m_componentWeapon->m_unk_1C;
    return m_componentWeapon->m_unk_18;
}

void CWeaponComponent::SetPremiumAmmo(int ammo)
{
    m_premiumAmmo = ammo;
}

int CWeaponComponent::GetPremiumAmmo() const
{
    return m_premiumAmmo;
}

void CWeaponComponent::SetAmmo(int ammo)
{
    m_ammo = ammo;
}

bool CWeaponComponent::ShootSoundLoops() const
{
    return BothNonEmpty(m_componentWeapon->m_unk_90, m_componentWeapon->m_unk_94);
}

bool CWeaponComponent::IsShooting() const
{
    return m_isShooting;
}

bool CWeaponComponent::IsShotgun() const
{
    return !m_componentWeapon->m_unk_8C.empty() || IComponent::m_gameObject->m_unk_7C == 0x2391;
}

void CWeaponComponent::PlayShellEffect()
{
    if (Application::GetInstance()->m_unk_AF && m_gameObject && m_gameObject->m_unk_F0)
        return;

    CGameObject *effectObject = CLevel::GetLevel()->GetElementById(m_componentWeapon->m_unk_74, true, false);
    if (!effectObject)
        return;

    if (UseDefaultShell(this))
        m_unk_24->addChild(effectObject->GetSceneNode());
    else
        m_unk_2C->addChild(effectObject->GetSceneNode());

    CEffectComponent *effect = static_cast<CEffectComponent *>(effectObject->GetComponent(0x47));
    effect->SetVisible(true);
    effect->Restart(false);
    return;
}

float CWeaponComponent::GetWeaponDamage()
{
    return getRand(m_componentWeapon->m_unk_10, m_componentWeapon->m_unk_14);
}

bool CWeaponComponent::IsBenelli() const
{
    return IComponent::m_gameObject->m_unk_7C == 0x2391;
}
