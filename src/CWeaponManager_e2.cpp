#include "game/CWeaponManager.h"
#include "game/CWeaponComponent.h"
#include "game/CComponentWeapon.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CBulletsManager.h"
#include "game/CBulletTime.h"
#include "game/CMemoryStream.h"

template <>
std::deque<std::pair<glitch::core::vector2d<float>, int> >::~deque() __attribute__((noinline));
template <>
std::vector<CGameObject *>::~vector() __attribute__((noinline));
template <>
std::_Deque_base<std::pair<glitch::core::vector2d<float>, int>, std::allocator<std::pair<glitch::core::vector2d<float>, int> > >
::_Deque_base(const std::allocator<std::pair<glitch::core::vector2d<float>, int> > &, size_t) __attribute__((noinline));

extern CBulletTime **g_00514698;

static inline int &GetAmmoSlot(CWeaponManager &manager, int type)
{
    return type == 0 ? manager.m_unk_0 : manager.m_unk_4[type - 1];
}

CWeaponManager::CWeaponManager()
    : m_unk_34(0)
    , m_unk_40(0)
    , m_unk_44(0)
    , m_unk_C0(0)
    , m_unk_C4(0, 0, 0)
    , m_unk_D0(1, 1, 1)
    , m_unk_DC(0)
    , m_unk_E0(0)
    , m_unk_E4(0)
    , m_unk_E8(0)
    , m_unk_EC(0)
    , m_unk_F0(0)
    , m_unk_F4(0)
    , m_unk_F8(0)
    , m_unk_FC(0)
    , m_unk_100(0)
    , m_unk_1BC(0, 0, 0)
    , m_unk_1C8(1, 1, 1)
    , m_unk_1D8(0, 0, 0)
    , m_unk_1E4()
    , m_unk_214(false)
    , m_unk_215(false)
    , m_unk_217(false)
    , m_unk_218(false)
    , m_unk_21C(0)
    , m_unk_220(1.0f)
    , m_unk_224(0)
    , m_unk_228(0)
    , m_unk_22C(0)
    , m_unk_230(0)
    , m_unk_234(0)
{
    m_unk_0 = 0;
    for (int i = 0; i < 9; ++i)
        m_unk_4[i] = 0;
}

CWeaponManager::~CWeaponManager()
{
}

__attribute__((noinline, optnone))
CWeaponManager::WeaponsState CWeaponManager::GetCurrentWeaponsState()
{
    WeaponsState state;
    for (int i = 0; i < 10; ++i)
        state.m_unk_C[i] = 0;
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>((*it)->GetComponent(0x1e));
        state.m_unk_0.push_back(weapon->GetWeaponID());
        state.m_unk_C[weapon->m_componentWeapon->m_unk_48] += weapon->m_ammo;
    }
    state.m_unk_C[0] += m_unk_0;
    for (int i = 1; i < 10; ++i)
        state.m_unk_C[i] += m_unk_4[i - 1];
    return state;
}

void CWeaponManager::RestoreLoadedAmmo(CWeaponComponent *weapon)
{
    int type = weapon->m_componentWeapon->m_unk_48;
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    if (CGameProgress::Singleton[0]->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(type))
        return;
    int index = weapon->m_componentWeapon->m_unk_48;
    int &ammo = GetAmmoSlot(*this, index);
    ammo = ammo + weapon->m_ammo - weapon->GetPremiumAmmo();
    int premium = weapon->GetPremiumAmmo();
    int weaponId = weapon->GetWeaponID();
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_upgradesManager.m_bulletsManager->UsePremiumAmmoForWeapon(weaponId, -premium);
    weapon->SetAmmo(0);
    weapon->SetPremiumAmmo(0);
}

int CWeaponManager::PickupAmmo(int type, int amount)
{
    int &ammo = GetAmmoSlot(*this, type);
    int total = amount + ammo;
    ammo = total;
    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_trophyManager.OnAmmoPickup(total);
    return amount;
}

void CWeaponManager::ClearAllWeapons()
{
    RestoreLoadedAmmoFromAllWeapons();
    StopAllWeaponSounds();
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        (*it)->SetVisible(false);
        if (*it) {
            delete *it;
            *it = 0;
        }
    }
    m_unk_28.clear();
    m_unk_34 = 0;
    m_unk_38 = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
}

void CWeaponManager::PlayPumpSound()
{
    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    CWeaponComponent *volatile checkedWeapon = weapon;
    checkedWeapon->PlayPumpSound();
}

bool CWeaponManager::IsShooting() const
{
    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    CWeaponComponent *volatile checkedWeapon = weapon;
    return checkedWeapon->IsShooting();
}

void CWeaponManager::SaveSave(CMemoryStream *stream)
{
    stream->Write(static_cast<int>(m_unk_28.size()));
    for (std::vector<CGameObject *>::iterator it = m_unk_28.begin(); it != m_unk_28.end(); ++it) {
        CWeaponComponent *weapon = static_cast<CWeaponComponent *>((*it)->GetComponent(0x1e));
        stream->Write(weapon->GetWeaponID());
        int type = weapon->m_componentWeapon->m_unk_48;
        if (CGameProgress::Singleton[0] == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
        if (CGameProgress::Singleton[0]->m_upgradesManager.m_bulletsManager->HasExplosiveBullets(type))
            stream->Write(0);
        else
            stream->Write(weapon->m_ammo);
    }
    CWeaponComponent *current = 0;
    if (m_unk_34)
        current = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    CWeaponComponent *volatile checkedCurrent = current;
    stream->Write(checkedCurrent->m_componentWeapon->m_unk_4);
    stream->Write(m_unk_0);
    for (int i = 1; i < 10; ++i)
        stream->Write(m_unk_4[i - 1]);
}

bool CWeaponManager::CurrentWeaponIsSniper() const
{
    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    CWeaponComponent *volatile checkedWeapon = weapon;
    return checkedWeapon->m_componentWeapon->m_unk_4 == 5;
}

void CWeaponManager::StopShooting(bool stop)
{
    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    CWeaponComponent *volatile checkedWeapon = weapon;
    if (checkedWeapon->ShootSoundLoops()) {
        CWeaponComponent *current = 0;
        if (m_unk_34)
            current = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
        CWeaponComponent *volatile checkedCurrent = current;
        checkedCurrent->StopPlayingShootSound(stop);
    }
}

int CWeaponManager::GetWeaponAnimationGroup() const
{
    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    CWeaponComponent *volatile checkedWeapon = weapon;
    return checkedWeapon->m_componentWeapon->m_unk_8;
}

float CWeaponManager::GetPlayerRunSpeedFactor() const
{
    if (*g_00514698 == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    bool active = (*g_00514698)->IsActive();
    CWeaponComponent *weapon = 0;
    if (m_unk_34)
        weapon = static_cast<CWeaponComponent *>(m_unk_34->GetComponent(0x1e));
    CWeaponComponent *volatile checkedWeapon = weapon;
    if (active) {
        volatile int branch = 1;
        (void)branch;
        return checkedWeapon->m_componentWeapon->m_unk_2C;
    }
    volatile int branch = 0;
    (void)branch;
    return checkedWeapon->m_componentWeapon->m_unk_28;
}
