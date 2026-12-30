#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"
#include "game/Application.h"
#include "game/GS_IngameLoading.h"

void CLevel::RunSpawnScript(int value)
{
    m_unk_394 = value;
}

bool CLevel::IsReloading()
{
    return m_isReloading;
}

void CLevel::ReloadRequest(bool enabled)
{
    m_isReloading = 1;
    if (!enabled) {
        return;
    }
    GS_IngameLoading *gS_IngameLoading = new GS_IngameLoading(0);
    Application::GetInstance()->m_gxStateStack.PushState(gS_IngameLoading);
}

void CLevel::StartFlash(int value)
{
    if (m_postEffects) {
        if (m_unk_17C != -1) {
            m_unk_184 = 0;
            m_unk_188 = 0;
            m_unk_17C = -1;
            m_postEffects->DesactivateEffect();
            if (!m_postEffects) {
                return;
            }
        }
        m_unk_17C = 2;
        m_unk_180 = 0;
    } else {
        m_unk_12C[7] = value;
        m_unk_12C[8] = 0xff;
    }
}
