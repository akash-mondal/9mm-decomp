#include "game/CrosshairManager.h"
#include "functions.h"
#include "globals.h"

void CrosshairManager::SetCrosshairType(CrosshairManager::ECrosshairType value)
{
    m_unk_C = value;
    ShowCrosshair(m_unk_10);
}

void CrosshairManager::SetCrosshairScale(float value)
{
    m_unk_3C.SetScaleAndRotation(value, value, 0.0f);
    m_unk_8C.SetScaleAndRotation(value, value, 0.0f);
}

void CrosshairManager::SetCrosshairPosition(int value, int value2)
{
    m_unk_14.SetPosition(value, value2);
    m_unk_3C.SetPosition(value, value2);
    m_unk_64.SetPosition(value, value2);
    m_unk_8C.SetPosition(value, value2);
}

void CrosshairManager::SetCrosshairColorTransform(unsigned int value, unsigned int value2)
{
    m_unk_14.SetColorTransform(value, value2);
    m_unk_3C.SetColorTransform(value, value2);
    m_unk_64.SetColorTransform(value, value2);
    m_unk_8C.SetColorTransform(value, value2);
}

CrosshairManager::~CrosshairManager()
{
}
