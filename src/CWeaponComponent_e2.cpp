#include "game/CWeaponComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CUpgradesManager.h"
#include "game/CMemoryStream.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
glitch::scene::ISceneNode *ConstructColladaScene(const char *);
template <>
std::deque<int>::~deque() ;

template <>
std::_Deque_base<int, std::allocator<int> >::_Deque_base(
    const std::allocator<int> &, std::size_t) ;

void CWeaponComponent::Enable(bool enable)
{
    m_unk_D = enable;
}

int CWeaponComponent::GetType() const
{
    return 0x1e;
}

void CWeaponComponent::PlayReloadSound()
{
    m_isShooting = false;
    glitch::core::stringc sound = m_componentWeapon->m_unk_7C;
    if (OwnerIsRemotePlayer()) {
        glitch::core::stringc::size_type position = sound.rfind("_st");
        if (position != glitch::core::stringc::npos)
            sound.replace(position, 3, "_m");
    }
    glitch::core::vector3df position = IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(sound.c_str(), position, 0, false);
}

void CWeaponComponent::PlayNoAmmoSound()
{
    m_isShooting = false;
    glitch::core::stringc sound = m_componentWeapon->m_unk_78;
    if (OwnerIsRemotePlayer()) {
        glitch::core::stringc::size_type position = sound.rfind("_st");
        if (position != glitch::core::stringc::npos)
            sound.replace(position, 3, "_m");
    }
    glitch::core::vector3df position = IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(sound.c_str(), position, 0, false);
}

void CWeaponComponent::PlayPumpSound()
{
    glitch::core::stringc sound = m_componentWeapon->m_unk_8C;
    if (OwnerIsRemotePlayer()) {
        glitch::core::stringc::size_type position = sound.rfind("_st");
        if (position != glitch::core::stringc::npos)
            sound.replace(position, 3, "_m");
    }
    glitch::core::vector3df position = IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(sound.c_str(), position, 0, false);
}

void CWeaponComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentWeapon = new CComponentWeapon();
        m_componentWeapon->Load(stream);
    } else {
        m_componentWeapon = static_cast<CComponentWeapon *>(IComponent::m_unk_8);
    }
    m_unk_34 = IComponent::m_gameObject->GetSceneNode();
    if (m_componentWeapon->m_unk_C) {
        m_unk_38 = ConstructColladaScene(IComponent::m_gameObject->m_unk_88.c_str());
    }
    if (m_componentWeapon == 0)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 100,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Weapons/WeaponComponent.cpp");
    StopPlayingShootSound(false);
    m_isShooting = false;
}

void CWeaponComponent::ReInit()
{
    m_isShooting = false;
    StopPlayingShootSound(false);
    m_unk_84 = 0;
}

CWeaponComponent::CWeaponComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
    m_ammo = 0;
    m_premiumAmmo = 0;
    m_unk_18 = false;
    m_componentWeapon = 0;
    m_unk_20 = 0;
    m_unk_24 = 0;
    m_unk_28 = 0;
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0;
    m_unk_38 = 0;
    m_gameObject = 0;
    m_isShooting = false;
    m_unk_70 = 0;
    m_unk_74 = 0;
    m_unk_79 = true;
    m_unk_7A = false;
    m_unk_7C = -1;
    m_unk_84 = 0;
    m_unk_88 = 0;
}

int CWeaponComponent::GetClipSize() const
{
    int weaponType = m_componentWeapon->m_unk_48;
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
               "../../src/GameProgress.h");
    if (CGameProgress::Singleton[0]->m_upgradesManager.IsXMagUnlocked(weaponType))
        return m_componentWeapon->m_unk_58 * 2;
    return m_componentWeapon->m_unk_58;
}

bool CWeaponComponent::OwnerIsRemotePlayer() const
{
    bool result = false;
    if (m_gameObject == 0)
        return result;
    if (m_gameObject->GetComponent(0x22) != 0)
        return true;
    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton == 0)
        return result;
    if (MpManager::Singleton->IsMultiplayerGame()) {
        if (m_gameObject->m_unk_175 == 0)
            return true;
    }
    return false;
}

CWeaponComponent::~CWeaponComponent()
{
    if (m_componentWeapon != 0 && m_componentWeapon != m_unk_8) {
        delete m_componentWeapon;
        m_componentWeapon = 0;
    }
    if (m_unk_38 != 0) {
        m_unk_38->remove();
        m_unk_38->drop();
    }
}
