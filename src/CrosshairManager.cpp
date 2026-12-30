#include "game/CrosshairManager.h"
#include "functions.h"
#include "globals.h"

static FORCE_INLINE HitIndicator MakeHitIndicator(const char *name)
{
    HitIndicator indicator(name, false);
    indicator.m_unk_28.set(0.0f, 0.0f, 0.0f);
    return indicator;
}

__attribute__((optnone, stack_protect))
CrosshairManager::CrosshairManager()
    : m_unk_0(), m_unk_C(ECROSSHAIR_TYPE_0), m_unk_10(true), m_unk_14(),
      m_unk_3C(), m_unk_64(), m_unk_8C()
{
    m_unk_14 = "pointer";
    m_unk_3C = "pointer_aim";
    m_unk_64 = "pointer_inactive";
    m_unk_8C = "pointer_headshot";

    m_unk_0.push_back(MakeHitIndicator("pointer_multi1"));
    m_unk_0.push_back(MakeHitIndicator("pointer_multi2"));
    m_unk_0.push_back(MakeHitIndicator("pointer_multi3"));
    m_unk_0.push_back(MakeHitIndicator("pointer_multi4"));
    m_unk_0.push_back(MakeHitIndicator("pointer_multi5"));
    m_unk_0.push_back(MakeHitIndicator("pointer_multi6"));
}

CrosshairManager::~CrosshairManager()
{
}

void CrosshairManager::SetCrosshairPosition(int value, int value2)
{
    m_unk_14.SetPosition(value, value2);
    m_unk_3C.SetPosition(value, value2);
    m_unk_64.SetPosition(value, value2);
    m_unk_8C.SetPosition(value, value2);
}

void CrosshairManager::SetCrosshairType(CrosshairManager::ECrosshairType value)
{
    m_unk_C = value;
    ShowCrosshair(m_unk_10);
}

void CrosshairManager::SetCrosshairColorTransform(unsigned int value, unsigned int value2)
{
    m_unk_14.SetColorTransform(value, value2);
    m_unk_3C.SetColorTransform(value, value2);
    m_unk_64.SetColorTransform(value, value2);
    m_unk_8C.SetColorTransform(value, value2);
}

void CrosshairManager::SetCrosshairScale(float value)
{
    m_unk_3C.SetScaleAndRotation(value, value, 0.0f);
    m_unk_8C.SetScaleAndRotation(value, value, 0.0f);
}
