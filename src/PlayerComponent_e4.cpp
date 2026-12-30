#include "std.h"
#include "fwd.h"

extern "C" int fn_00444632(void *, CGameObject *const &);
extern "C" void fn_0044463e(void *, void *);

typedef std::string SoundString;

namespace std {

extern template class basic_string<char>;

template <>
std::pair<_Rb_tree_const_iterator<CGameObject *>, bool>
set<CGameObject *>::insert(CGameObject *const &value);

template <>
__attribute__((always_inline))
inline _Rb_tree<CGameObject *, CGameObject *, std::_Identity<CGameObject *>,
                std::less<CGameObject *>, std::allocator<CGameObject *> >::~_Rb_tree()
{
    fn_0044463e(this, _M_begin());
}

template <>
__attribute__((always_inline))
inline void _Rb_tree<CGameObject *, CGameObject *, std::_Identity<CGameObject *>,
                     std::less<CGameObject *>, std::allocator<CGameObject *> >::clear()
{
    fn_0044463e(this, _M_begin());
    _M_leftmost() = _M_end();
    _M_root() = 0;
    _M_rightmost() = _M_end();
    _M_impl._M_node_count = 0;
}

}

#include "game/PlayerComponent.h"
#include "game/CBulletTime.h"
#include "game/CComponentWeapon.h"
#include "game/CGameCamera.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/CWayPointObject.h"
#include "game/CWeaponComponent.h"
#include "game/CWeaponManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/PlayerAnimationComponent.h"
#include "game/VoxSoundManager.h"
#include "Menus/HudState.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"

struct WeaponAnimationGroup
{
    char pad_0[8];
    const char *m_animationName;
    char pad_C[12];
};

extern float *g_0051474c;
extern CBulletTime **g_00514698;
extern MpManager **g_00514668;
extern VoxSoundManager **g_00514678;
extern WeaponAnimationGroup *g_0051498c;

static_assert(__builtin_offsetof(PlayerComponent, m_unk_3BC) == 0x3BC, "deque offset");
static_assert(__builtin_offsetof(PlayerComponent, m_unk_3F0) == 0x3F0, "set offset");

int getRand(int, int);

static inline float AbsFloat(float value)
{
    union {
        float f;
        unsigned int bits;
    } bits;
    bits.f = value;
    bits.bits &= 0x7fffffffU;
    return bits.f;
}

void PlayerComponent::SaveSave(CMemoryStream *stream)
{
    stream->Write(CLevel::GetLevel()->m_unk_84);
    stream->Write(m_autoRun);
    stream->Write(m_unk_3B3);
    stream->Write(m_unk_484);
}

void PlayerComponent::Enable(bool enable)
{
    if (!CLevel::GetLevel()->m_unk_70) {
        CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(enable);
        if (m_unk_17C)
            CPlayerControl::EnablePlayerControl(enable);
    }

    m_unk_D = enable;
}

__attribute__((optnone)) void PlayerComponent::UpdateRollIntensity(glitch::core::vector2df roll)
{
    if (roll.X != 0.0f || roll.Y != 0.0f) {
        float intensity = AbsFloat(roll.X) + AbsFloat(roll.Y);
        roll.X /= intensity;
        roll.Y /= intensity;
        m_unk_444 = roll.Y >= 0.0f ? roll.Y : 0.0f;
        m_unk_448 = roll.Y < 0.0f ? -roll.Y : 0.0f;
        m_unk_43C = roll.X < 0.0f ? -roll.X : 0.0f;
        m_unk_440 = roll.X >= 0.0f ? roll.X : 0.0f;
    } else {
        m_unk_444 = 0.0f;
        m_unk_448 = 0.0f;
        m_unk_43C = 0.0f;
        m_unk_440 = 0.0f;
    }
}

void PlayerComponent::SetTargetedBy(CGameObject *object, bool targeted)
{
    if (CLevel::GetLevel()->m_unk_70)
        return;

    if (targeted) {
        m_unk_3F0.insert(object);
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->AddRadarTarget(object);
    } else {
        fn_00444632(&m_unk_3F0, object);
        if (FlashManager::GetInstance()->GetHud()) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->RemoveRadarTarget(object);
        }
        return;
    }

    if (m_unk_25C <= 0)
        return;
    const int &delay = std::max(m_unk_25C, 3000);
    m_unk_25C = delay;
}

PlayerComponent::~PlayerComponent()
{
    CPlayerControl::EnablePlayerControl(false);
    if (m_wayPointObject) {
        delete m_wayPointObject;
        m_wayPointObject = 0;
    }
    m_unk_D = false;
}

void PlayerComponent::UpdateDelayedSMTurnOff(int delta)
{
    if (m_unk_478 > 0 && m_unk_180 != 4) {
        m_unk_478 -= delta;
        if (m_unk_478 < 0) {
            if (!*g_00514698)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10,
                       "../../src/Game/Gameplay/BulletTime.h");
            (*g_00514698)->Deactivate();
            m_gameCamera->SetFovInterpolation(*g_0051474c, 100.0f);
        }
    }
}

void PlayerComponent::UpdateAutoFireAfterAim()
{
    if (!m_unk_47C)
        return;

    if (m_playerAnimationComponent->IsReadyToShoot()) {
        bool wasAiming = m_unk_29;
        m_unk_29 = true;
        UpdateFire();
        if (!wasAiming)
            m_unk_29 = false;
        m_unk_47C = false;
    }
}

void PlayerComponent::UpdateAutoStandUp(int delta)
{
    if (m_unk_470 > 0) {
        m_unk_470 -= delta;
        if (m_unk_470 <= 0) {
            bool wasAiming = m_unk_29;
            m_unk_29 = true;
            UpdateFire();
            if (!wasAiming)
                m_unk_29 = false;
            m_unk_474 = CurrentWeaponShotgun() ? 1100 : 600;
        }
    }

    if (m_unk_474 > 0) {
        m_unk_474 -= delta;
        if (m_unk_474 <= 0) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->SetCrouching(true, true);
        }
    }
}

void PlayerComponent::PlayDeathSound() const
{
    std::string sounds[2] = {"sfx_mc_death_1", "sfx_mc_death_2"};
    int soundIndex = getRand(0, 1);
    glitch::core::vector3df position(0.0f, 0.0f, 0.0f);
    const char *sound = sounds[soundIndex].c_str();

    if (!VoxSoundManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
               "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void PlayerComponent::StartChangingWeapons()
{
    m_playerAnimationComponent->TorsoAnimStart("mc_weapon_change", false, 1.0f, 300);
    m_unk_46D = true;
    m_unk_490 = false;
    CLevel::GetLevel()->m_weaponManager->StopShooting(false);

    if (!*g_00514668)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
               "../../src/MultiplayerManager/MpManager.h");
    if ((*g_00514668)->IsMultiplayerGame()) {
        if (!*g_00514668)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6e,
                   "../../src/MultiplayerManager/MpManager.h");
        (*g_00514668)->MP_AddChangeWeaponMessage((*g_00514668)->m_unk_4);
    }
}

void PlayerComponent::StartReloadAnim()
{
    m_unk_1D6 = true;
    if (m_isSprinting) {
        if (static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_4 != 1 ||
            static_cast<CWeaponComponent *>(CLevel::GetLevel()->m_weaponManager->GetCurrentWeaponComponent())->m_componentWeapon->m_unk_C) {
            CLevel::GetLevel()->m_weaponManager->SetWeaponVisible(true);
        }
    }

    int animationGroup = CLevel::GetLevel()->m_weaponManager->GetWeaponAnimationGroup();
    m_playerAnimationComponent->TorsoAnimStart(g_0051498c[animationGroup].m_animationName, false, 1.0f, 300);
    UpdateReloadAnim();
}

void PlayerComponent::BeforeReload()
{
    CheckInteract(false);
    m_unk_3F0.clear();
    m_unk_408 = 0;
    if (FlashManager::GetInstance()) {
        FlashManager *manager = FlashManager::GetInstance();
        if (manager->GetHud()) {
            static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ClearRadarTargets();
        }
    }
}

void PlayerComponent::EnableMinigame(bool enable)
{
    if (enable)
        SetState(3);
    else if (m_unk_180 != 4)
        SetState(0);
}
