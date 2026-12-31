#include "game/CrosshairManager.h"
#include "game/Application.h"
#include "game/CLevel.h"
#include "game/HitIndicator.h"

static const int HIT_INDICATOR_TIME_MS = 333;

void CrosshairManager::SetCrosshairScale(float value)
{
    m_unk_3C.SetScaleAndRotation(value, value, 0.0f);
    m_unk_8C.SetScaleAndRotation(value, value, 0.0f);
}

void CrosshairManager::SetCrosshairColorTransform(unsigned int value, unsigned int value2)
{
    m_unk_14.SetColorTransform(value, value2);
    m_unk_3C.SetColorTransform(value, value2);
    m_unk_64.SetColorTransform(value, value2);
    m_unk_8C.SetColorTransform(value, value2);
}

void CrosshairManager::ShowCrosshair(bool isVisible)
{
    m_unk_10 = isVisible;

    bool showHeadshot = false;
    bool showInactive = false;
    bool showNormal = false;
    bool showAim = false;
    if (isVisible) {
        showNormal = m_unk_C != ECROSSHAIR_TYPE_4;
        showAim = m_unk_C == ECROSSHAIR_TYPE_1;
        showInactive = m_unk_C == ECROSSHAIR_TYPE_2;
        showHeadshot = m_unk_C == ECROSSHAIR_TYPE_3;
    }

    m_unk_14.SetVisible(showNormal);
    m_unk_3C.SetVisible(showAim);
    m_unk_64.SetVisible(showInactive);
    m_unk_8C.SetVisible(showHeadshot);
}

void CrosshairManager::SetCrosshairType(CrosshairManager::ECrosshairType value)
{
    m_unk_C = value;
    ShowCrosshair(m_unk_10);
}

void CrosshairManager::SetCrosshairPosition(int value, int value2)
{
    m_unk_14.SetPosition(value, value2);
    m_unk_3C.SetPosition(value, value2);
    m_unk_64.SetPosition(value, value2);
    m_unk_8C.SetPosition(value, value2);
}

CrosshairManager::~CrosshairManager()
{
}

void CrosshairManager::Update()
{
    const int elapsedMs = Application::GetInstance()->m_unk_74;
    for (std::vector<HitIndicator>::iterator it = m_unk_0.begin(); it != m_unk_0.end(); ++it) {
        if (it->m_unk_34 == 0)
            continue;

        it->m_unk_34 -= elapsedMs;
        if (it->m_unk_34 <= 0) {
            it->m_unk_34 = 0;
            it->m_flashCharacter.SetVisible(false);
        } else {
            int x, y;
            CLevel::GetLevel()->GetScreenCoordinatesFrom3DPosition(it->m_unk_28, x, y);
            it->m_flashCharacter.SetPosition(x, y);
        }
    }
}

void CrosshairManager::ShowHitIndicator(const glitch::core::vector3df &position)
{
    // a free indicator, otherwise the one that disappears first
    HitIndicator *indicator = NULL;
    int shortestTime = 0;
    for (std::vector<HitIndicator>::iterator it = m_unk_0.begin(); it != m_unk_0.end(); ++it) {
        if (it->m_unk_34 == 0) {
            indicator = &*it;
            break;
        }
        if (shortestTime == 0 || shortestTime > it->m_unk_34) {
            indicator = &*it;
            shortestTime = it->m_unk_34;
        }
    }

    indicator->m_unk_28 = position;
    indicator->m_unk_34 = HIT_INDICATOR_TIME_MS;
    indicator->m_flashCharacter.SetVisible(true);

    int x, y;
    CLevel::GetLevel()->GetScreenCoordinatesFrom3DPosition(indicator->m_unk_28, x, y);
    indicator->m_flashCharacter.SetPosition(x, y);
}

static FORCE_INLINE HitIndicator MakeHitIndicator(const char *name)
{
    HitIndicator indicator(name, false);
    indicator.m_unk_28.set(0.0f, 0.0f, 0.0f);
    return indicator;
}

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
