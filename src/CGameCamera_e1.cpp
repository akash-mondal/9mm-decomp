#include "game/CGameCamera.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/quaternion.h"

void CGameCamera::SwitchAnim()
{
}

void CGameCamera::SetDirectionToReach(const glitch::core::vector3df &vector3df2, const glitch::core::vector3df &vector3df3, float value, bool enabled)
{
}

void CGameCamera::ResetInterpolation()
{
    m_unk_39D = 1;
}

void CGameCamera::SetRotation(const glitch::core::quaternion &value)
{
}

int CGameCamera::GetCameraState()
{
    return m_cameraState;
}

bool CGameCamera::IsActiveCamera()
{
    return g_sceneManager->m_cameraSceneNode == m_unk_20C;
}

void CGameCamera::StartShakeEffect(int value, float value2, float value3)
{
    CGameCamera::ShakeEffect shakeEffect;
    shakeEffect.m_unk_8 = value;
    shakeEffect.m_unk_0 = value2;
    shakeEffect.m_unk_4 = value3;
    m_unk_294.push_back(shakeEffect);
}

void CGameCamera::SetFovInterpolation(float value, float value2)
{
    m_unk_260 = value * 3.2e+02f / 4.8e+02f * 0.017453292f;
    m_unk_25C = value2 * 3.2e+02f / 4.8e+02f * 0.017453292f;
}
