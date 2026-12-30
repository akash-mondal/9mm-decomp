#include "game/CWeaponComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CMemoryStream.h"
#include "game/MpManager.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"

glitch::scene::ISceneNode *ConstructColladaScene(const char *);
extern char g_00520a28[];

extern "C" unsigned char IsXMagUnlockedRaw(const CUpgradesManager *, int);
extern "C" int DequeDistanceRaw(const void *, const void *);
extern "C" int *DequeIndexRaw(const void *, int);
#pragma redefine_extname IsXMagUnlockedRaw __ZNK16CUpgradesManager14IsXMagUnlockedEi
#pragma redefine_extname DequeDistanceRaw __ZStmiIiRiPiENSt15_Deque_iteratorIT_T0_T1_E15difference_typeERKS6_S9_
#pragma redefine_extname DequeIndexRaw __ZNKSt15_Deque_iteratorIiRiPiEixEi

template <>
std::deque<int>::~deque() __attribute__((noinline));
template <>
std::_Deque_base<int, std::allocator<int> >::_Deque_base(
    const std::allocator<int> &, std::size_t) __attribute__((noinline));

CWeaponComponent::~CWeaponComponent()
{
    *reinterpret_cast<void **>(this) = &g_00520a28;
    if (m_componentWeapon != 0 && m_componentWeapon != m_unk_8) {
        delete m_componentWeapon;
        m_componentWeapon = 0;
    }
    if (m_unk_38 != 0) {
        m_unk_38->remove();
        m_unk_38->drop();
    }
}

bool CWeaponComponent::OwnerIsRemotePlayer() const
{
    if (m_gameObject == 0)
        return false;
    if (m_gameObject->GetComponent(0x22) != 0)
        return true;
    if (MpManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton == 0)
        return false;
    if (MpManager::Singleton->IsMultiplayerGame())
        return m_gameObject->m_unk_175 == 0;
    return false;
}

__attribute__((optnone))
int CWeaponComponent::GetClipSize() const
{
    int weaponType = m_componentWeapon->m_unk_48;
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b,
               "../../src/GameProgress.h");
    if (IsXMagUnlockedRaw(&CGameProgress::Singleton[0]->m_upgradesManager, weaponType) != 0)
        return m_componentWeapon->m_unk_58 * 2;
    return m_componentWeapon->m_unk_58;
}

CWeaponComponent::CWeaponComponent(CGameObject *gameObject)
{
    *reinterpret_cast<void **>(this) = &g_00520a28;
    IComponent::m_gameObject = gameObject;
    IComponent::m_unk_8 = 0;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;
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
    m_unk_80 = -1;
    m_unk_84 = 0;
    m_unk_88 = 0;
}

void CWeaponComponent::Update(int delta)
{
    if (!OwnerIsRemotePlayer()) {
        if (false) {
            for (int i = 0; i != static_cast<int>(m_unk_44.size()); ++i)
                m_unk_44[i] -= delta;
        }
        if (false) {
            if (!m_unk_44.empty()) {
                if (m_unk_44[0] < 0) {
                    glitch::core::vector3df position = IComponent::m_gameObject->GetSceneNode()->getAbsolutePosition();
                    if (VoxSoundManager::Singleton == 0)
                        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
                               "../../src/IO/Audio/VoxSoundManager.h");
                    VoxSoundManager::Singleton->PlayEvent("env_bullet_shells", position, 0);
                    m_unk_44.pop_front();
                }
            }
        }
    }
    m_unk_74 += delta;
    if (m_unk_78)
        StopPlayingShootSound(false);
}

void CWeaponComponent::ReInit()
{
    m_isShooting = false;
    StopPlayingShootSound(false);
    m_unk_84 = 0;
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

__attribute__((optnone))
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

__attribute__((optnone))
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

__attribute__((optnone))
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

int CWeaponComponent::GetType() const
{
    return 0x1e;
}

void CWeaponComponent::Enable(bool enable)
{
    m_unk_D = enable;
}
