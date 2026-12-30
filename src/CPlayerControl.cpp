#include "game/CPlayerControl.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/CWeaponManager.h"
#include "game/PlayerComponent.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

bool CPlayerControl::ControlActive()
{
    return m_unk_14 != 0.0f || m_unk_18 != 0.0f;
}

bool CPlayerControl::ControlMovementActive()
{
    return m_unk_14 * m_unk_14 + m_unk_18 * m_unk_18 > 4.0f;
}

bool CPlayerControl::ControlRunActive()
{
    return m_unk_14 * m_unk_14 + m_unk_18 * m_unk_18 > 400.0f;
}

void CPlayerControl::RotateCameraTo(float yaw, float pitch)
{
    m_unk_13C = yaw;
    m_unk_140 = pitch;
}

bool CPlayerControl::CheckForLookAround(void *data)
{
    PlayerComponent *player = static_cast<PlayerComponent *>(data);
    if (player == 0)
        return false;

    float threshold = static_cast<float>(player->m_unk_150);
    if (player->m_unk_154 >= threshold || player->m_unk_158 >= threshold) {
        player->m_unk_154 = 0.0f;
        player->m_unk_158 = 0.0f;
        player->m_unk_15C = false;
        return true;
    }

    return false;
}

void CPlayerControl::RotateTo(float target, int speed)
{
    if (speed <= 0) {
        std::printf("assert %s failed(%d) %s\n", "speed > 0", 0x6ba,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerControl.cpp");
    }

    float rotation = target - m_unk_4->m_unk_64.Z;
    while (rotation >= 180.0f)
        rotation -= 360.0f;
    while (rotation < -180.0f)
        rotation += 360.0f;

    m_unk_128 = rotation;
    int duration = __builtin_abs(static_cast<int>(rotation)) * 1000 / speed;
    m_unk_124 = duration;
    m_unk_120 = duration;
}

void CPlayerControl::PitchTo(float target, int speed)
{
    if (speed <= 0) {
        std::printf("assert %s failed(%d) %s\n", "speed > 0", 0x6d1,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerControl.cpp");
    }

    PlayerComponent *player =
        static_cast<PlayerComponent *>(m_unk_4->GetComponent(0x21));
    float currentPitch = player->GetAimPitch();
    float rotation = target - currentPitch;
    while (rotation >= 180.0f)
        rotation -= 360.0f;
    while (rotation < -180.0f)
        rotation += 360.0f;

    m_unk_134 = rotation;
    int duration = __builtin_abs(static_cast<int>(rotation)) * 1000 / speed;
    m_unk_130 = duration;
    m_unk_12C = duration;
}

void CPlayerControl::PitchTo(const glitch::core::vector3df &target, int speed)
{
    const glitch::core::vector3df &position = m_unk_4->m_unk_58;
    float deltaX = target.X - position.X;
    float deltaY = target.Y - position.Y;
    float horizontalDistance = __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY);
    float verticalDistance = target.Z - position.Z;
    float angle = static_cast<float>(
        atan2(static_cast<double>(verticalDistance),
              static_cast<double>(horizontalDistance)) *
        57.29577951308232);
    PitchTo(angle, speed);
}

void CPlayerControl::RotateTo(const glitch::core::vector3df &target, int speed)
{
    if (speed <= 0) {
        std::printf("assert %s failed(%d) %s\n", "speed > 0", 0x6c2,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/Player/PlayerControl.cpp");
    }

    glitch::core::vector2df direction(
        target.X - m_unk_4->m_unk_58.X,
        target.Y - m_unk_4->m_unk_58.Y);
    RotateTo(static_cast<float>(-90.0 - direction.getAngle()), speed);
}

int CPlayerControl::LookAt(const glitch::core::vector3df &target, int speed)
{
    RotateTo(target, speed);
    return m_unk_120;
}

float CPlayerControl::GetSensitivityY()
{
    float cameraScale = CLevel::GetLevel()->m_gameCamera->m_unk_264;
    float weaponScale =
        CLevel::GetLevel()->m_weaponManager->m_unk_104.m_unk_0 ? 0.35f : 1.0f;
    float sensitivity = m_unk_24;
    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                    "../../src/GameSettings.h");
    }
    return sensitivity * CGameSettings::Singleton->m_unk_54 * cameraScale *
           weaponScale;
}

float CPlayerControl::GetSensitivityX()
{
    float cameraScale = CLevel::GetLevel()->m_gameCamera->m_unk_264;
    float weaponScale =
        CLevel::GetLevel()->m_weaponManager->m_unk_104.m_unk_0 ? 0.35f : 1.0f;
    float sensitivity = m_unk_20;
    if (!CGameSettings::Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                    "../../src/GameSettings.h");
    }
    return sensitivity * CGameSettings::Singleton->m_unk_54 * cameraScale *
           weaponScale;
}

CPlayerControl::~CPlayerControl()
{
    EnablePlayerControl(false);
}
