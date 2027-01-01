#include "glitch/ps/PSConstants.h"
#include "game/CPlayerBaseComponent.h"
#include "game/CBulletTime.h"
#include "game/CComponentPlayerBaseComponent.h"
#include "game/CDamage.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CHealthComponent.h"
#include "game/CLevel.h"
#include "game/CMemoryStream.h"
#include "game/FlashManager.h"
#include "game/MaterialEvents.h"
#include "game/PlayerComponent.h"
#include "game/VoxSoundManager.h"
#include "Menus/HudState.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector2d.h"

int getRand(int, int);
const std::string &GetFootstepSoundEvent(int material, bool running);

namespace {

extern const char *const hurt_direction[16] = {
    "0deg", "22deg", "45deg", "67deg", "90deg", "112deg", "135deg", "157deg",
    "180deg", "202deg", "225deg", "247deg", "270deg", "292deg", "315deg", "337deg"
};

const int HURT_EFFECTS = 3;
const int HURT_EFFECT_TIME = 2000;

}

static inline bool IsHudHidden()
{
    CLevel::GetLevel();
    return CLevel::s_bHideInterface;
}

void CPlayerBaseComponent::Init()
{
    Enable(false);
    m_unk_24 = static_cast<int>(m_componentPlayerBaseComponent->m_unk_8);
}

void CPlayerBaseComponent::Update(int)
{
}

void CPlayerBaseComponent::OnEvent(int, const void *)
{
}

void CPlayerBaseComponent::ResetFootsteps()
{
    m_unk_10 = 0;
    m_unk_14 = 0;
    m_unk_18 = 0;
}

void CPlayerBaseComponent::ResetComponent()
{
    m_unk_10C = -1;
    m_unk_E4.SetVisible(true);
    ResetFootsteps();
}

void CPlayerBaseComponent::StartRandomHurtEffect()
{
    if (static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_DA || IsHudHidden())
        return;
    {

    switch (m_unk_2C) {
    case 0: {
        int index = getRand(0, 2);
        m_hurtEffects[index].m_character.SetVisible(true);
        m_hurtEffects[index].m_character.GotoFrame(0, true);
        m_hurtEffects[index].m_time = HURT_EFFECT_TIME;
        m_unk_2C = 1;
        break;
    }
    case 1: {
        int skip = getRand(0, 1);
        for (int i = 0; i != HURT_EFFECTS; ++i) {
            if (m_hurtEffects[i].m_time == 0) {
                if (skip == 0) {
                    m_hurtEffects[i].m_time = HURT_EFFECT_TIME;
                    m_hurtEffects[i].m_character.SetVisible(true);
                    m_hurtEffects[i].m_character.GotoFrame(0, true);
                    break;
                }
                skip--;
            }
        }
        m_unk_2C = 2;
        break;
    }
    case 2: {
        for (int i = 0; i != HURT_EFFECTS; ++i) {
            if (m_hurtEffects[i].m_time == 0) {
                m_hurtEffects[i].m_time = HURT_EFFECT_TIME;
                m_hurtEffects[i].m_character.SetVisible(true);
                m_hurtEffects[i].m_character.GotoFrame(0, true);
                m_unk_2C = 3;
                break;
            }
        }
        break;
    }
    case 3: {
        int index = getRand(0, 2);
        m_hurtEffects[index].m_time = HURT_EFFECT_TIME;
        m_unk_2C = 3;
        break;
    }
    }
    }
}

void CPlayerBaseComponent::ShowHurtDirection(CGameObject *target)
{
    if (!target)
        return;

    CGameCamera *camera = CLevel::GetLevel()->m_gameCamera;
    glitch::core::vector2df direction(
        target->m_unk_58.X - IComponent::m_gameObject->m_unk_58.X,
        target->m_unk_58.Y - IComponent::m_gameObject->m_unk_58.Y);

    float angle = static_cast<float>(-90.0 - direction.getAngle()) - camera->m_unk_64.Z;
    while (angle >= 360.0f)
        angle -= 360.0f;
    while (angle < 0.0f)
        angle += 360.0f;

    angle = -90.0f - angle;
    while (angle >= 360.0f)
        angle -= 360.0f;
    while (angle < 0.0f)
        angle += 360.0f;

    int directionIndex = static_cast<int>((angle + 11.25f) / 22.5f);
    directionIndex = (directionIndex + 16) % 16;

    m_unk_E4.SetVisible(true);
    m_unk_E4.GotoFrame(hurt_direction[directionIndex], true);
}

void CPlayerBaseComponent::ReceiveDamage(const CDamage &damage)
{
    CGameObject *attacker = damage.m_gameObject;
    m_unk_24 = static_cast<int>(m_componentPlayerBaseComponent->m_unk_8);
    ShowHurtDirection(attacker);
    int time = CBulletTime::GetInstance()->GetPlayTime();
    if (m_unk_30 > time - 2000) {
        m_unk_30 = time;
        StartRandomHurtEffect();
    }
    m_unk_30 = time;
}

void CPlayerBaseComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentPlayerBaseComponent = new CComponentPlayerBaseComponent();
        m_componentPlayerBaseComponent->Load(stream);
    } else {
        m_componentPlayerBaseComponent =
            static_cast<CComponentPlayerBaseComponent *>(m_unk_8);
    }

    if (!m_componentPlayerBaseComponent)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x4f,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerBaseComponent.cpp");

    m_hurtEffects[0].m_character = "hurtanim1";
    m_hurtEffects[0].m_time = 0;
    m_hurtEffects[1].m_character = "hurtanim2";
    m_hurtEffects[1].m_time = 0;
    m_hurtEffects[2].m_character = "hurtanim3";
    m_hurtEffects[2].m_time = 0;
    m_unk_BC = "bloodscreen";
    m_unk_E4 = "hurt_direction";
}

CPlayerBaseComponent::~CPlayerBaseComponent()
{
}

void CPlayerBaseComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

void CPlayerBaseComponent::StartFootsteps(int first, int second, int third)
{
    m_unk_10 = first;
    m_unk_14 = third;
    m_unk_18 = second;
}

void CPlayerBaseComponent::UpdateHurtEffects()
{
    int elapsed = CBulletTime::GetInstance()->GetTimeDelta();
    for (int i = 0; i != HURT_EFFECTS; ++i) {
        if (m_hurtEffects[i].m_time) {
            m_hurtEffects[i].m_time -= elapsed;
            if (m_hurtEffects[i].m_time < 0 || static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_DA || IsHudHidden()) {
                m_hurtEffects[i].m_time = 0;
                m_unk_2C = m_unk_2C > 4 ? 3 : (m_unk_2C > 0 ? m_unk_2C - 1 : 0);
                m_hurtEffects[i].m_character.SetVisible(false);
            }
        }
    }

    float maxHealth = IComponent::m_gameObject->m_healthComponent->GetMaxHealth();
    float health = IComponent::m_gameObject->m_healthComponent->m_unk_14;
    if (!FlashManager::GetInstance()->GetHud())
        return;

    int alpha;
    if (!IComponent::m_gameObject->IsDead()
        && (!static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->m_unk_DA
            || CLevel::GetLevel()->GetPlayerComponent()->m_gameCamera->GetCameraState() == 5)
        && !IsHudHidden()) {
        float ratio = health / maxHealth;
        alpha = ratio < 0.7f ? static_cast<int>((0.7f - ratio) * 364.2857f) : 0;
    } else {
        alpha = 0;
    }
    if (m_unk_10C != alpha) {
        m_unk_10C = alpha;
        m_unk_BC.SetVisible(alpha > 0);
        m_unk_BC.SetAlpha(alpha / 255.0f);
    }
}

CPlayerBaseComponent::CPlayerBaseComponent(CGameObject *gameObject)
    : IComponent(gameObject)
    , m_unk_2C(0)
    , m_unk_30(0)
    , m_unk_34(false)
{
    m_gameObject = gameObject;
    m_unk_10C = -1;
    m_unk_E4.SetVisible(true);
    ResetFootsteps();
}

void CPlayerBaseComponent::PlayBodyRollSound()
{
    glitch::core::vector3df start = IComponent::m_gameObject->GetPosition();
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    ECollisionTypes material;
    CLevel::GetLevel()->CollisionCheck(glitch::core::vector3df(start), IComponent::m_gameObject->m_unk_CC, start + glitch::core::vector3df(0.0f, 0.0f, -40.0f), hit, triangle, material, true);
    IComponent::m_gameObject->m_unk_44 = material;

    for (int i = 0; i != 19; ++i) {
        if (MATERIAL_JUMP_EVENTS[i].first == material)
            VoxSoundManager::GetInstance()->Play(MATERIAL_JUMP_EVENTS[i].second.second.c_str(), glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
}

void CPlayerBaseComponent::PlayJumpStartSound()
{
    int material = IComponent::m_gameObject->m_unk_44;
    for (int i = 0; i != 19; ++i) {
        int eventMaterial = MATERIAL_JUMP_EVENTS[i].first;
        if (material == eventMaterial)
            VoxSoundManager::GetInstance()->Play(MATERIAL_JUMP_EVENTS[i].second.first.c_str(), glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0, false);
    }
}

void CPlayerBaseComponent::PlayFootstepSound()
{
    glitch::core::vector3df start = IComponent::m_gameObject->GetPosition();
    glitch::core::vector3df hit(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df triangle;
    ECollisionTypes material;
    CLevel::GetLevel()->CollisionCheck(glitch::core::vector3df(start), IComponent::m_gameObject->m_unk_CC, start + glitch::core::vector3df(0.0f, 0.0f, -50.0f), hit, triangle, material, true);
    IComponent::m_gameObject->m_unk_44 = material;

    VoxSoundManager::GetInstance()->PlayEvent(GetFootstepSoundEvent(material, false).c_str(), start, 0);
}

void CPlayerBaseComponent::ClearHurtEffects()
{
    m_unk_2C = 0;
    if (VoxSoundManager::GetInstance()->IsPlaying("sfx_blood_screen_start_loop"))
        VoxSoundManager::GetInstance()->Stop("sfx_blood_screen_start_loop", 0);
}

void CPlayerBaseComponent::RegenerateHealth(int deltaTime)
{
    if (IComponent::m_gameObject->IsDead())
        return;

    float maxHealth = m_gameObject->GetMaxHealth();
    float gain = m_componentPlayerBaseComponent->m_unk_4 * deltaTime * 0.001f;
    switch (CGameSettings::GetInstance()->m_unk_58) {
    case 2:
        gain *= 0.9f;
        break;
    case 3:
        gain *= 0.5f;
        break;
    }

    m_unk_24 -= deltaTime;
    if (m_gameObject->GetHealth() < maxHealth && m_unk_24 < 0) {
        m_gameObject->SetHealth(m_gameObject->GetHealth() + gain);
        if (m_gameObject->GetHealth() > maxHealth) {
            m_gameObject->SetHealth(maxHealth);
            ClearHurtEffects();
        }
    }
}

void CPlayerBaseComponent::UpdateBase(int deltaTime)
{
    RegenerateHealth(deltaTime);
    UpdateHurtEffects();
    if (!m_unk_E4.IsPlaying())
        m_unk_E4.SetVisible(false);

    if (m_unk_10 > 0) {
        m_unk_1C += deltaTime;
        m_unk_10 -= deltaTime;
        if (m_unk_1C > m_unk_18) {
            for (int i = 0; i != 19; ++i) {
                if (m_unk_14 == MATERIAL_FOOTSTEP_EVENTS[i].first) {
                    VoxSoundManager::GetInstance()->PlayEvent(MATERIAL_FOOTSTEP_EVENTS[i].second.first.c_str(), glitch::core::vector3df(0.0f, 0.0f, 0.0f), 0);
                    m_unk_1C = 0;
                }
            }
        }
    }

    if (m_unk_2C == 2 || m_unk_2C == 3) {
        if (!VoxSoundManager::GetInstance()->IsPlaying("sfx_blood_screen_start_loop"))
            VoxSoundManager::GetInstance()->Play("sfx_blood_screen_start_loop", glitch::core::vector3df(0.0f, 0.0f, 0.0f), 1000, false);
    } else if (VoxSoundManager::GetInstance()->IsPlaying("sfx_blood_screen_start_loop")) {
        VoxSoundManager::GetInstance()->Stop("sfx_blood_screen_start_loop", 1000);
    }
}

int CPlayerBaseComponent::GetType() const
{
    return 0x1d;
}

DEFINED_IN_HEADER(CComponentPlayerBaseComponent::~CComponentPlayerBaseComponent() {})

void CComponentPlayerBaseComponent::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadFloat();
    m_unk_8 = stream->ReadFloat();
}
