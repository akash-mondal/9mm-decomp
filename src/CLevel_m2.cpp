#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/CArmorManager.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CSpawnPointObject.h"
#include "game/CStrings.h"
#include "game/CTrophyManager.h"
#include "game/CZone.h"
#include "game/CZonesManager.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/PostEffects.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

extern void GXCharToChar(char *dst, const char *src, bool flag);
extern int random(int minVal, int maxVal);
extern float k_00474f60[];

static inline Menus::HudState *getHud()
{
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
}

void CLevel::UpdatePostEffect(int dtMs)
{
    if (m_unk_17C == -1)
        return;

    float elapsed = static_cast<float>(m_unk_180) * 0.001f;
    switch (m_unk_17C)
    {
    case 0:
        UpdatePostEffect_Hurt(elapsed, false);
        break;
    case 1:
        UpdatePostEffect_Hurt(elapsed, true);
        break;
    case 2:
        UpdatePostEffect_Flash(elapsed);
        break;
    case 3:
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_7);
        reinterpret_cast<PostEffects::EffectParamLens *>(m_postEffects->m_unk_C[7])->m_unk_C = 1.6f;
        break;
    case 4:
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_8);
        break;
    case 5:
        UpdatePostEffect_Shock(elapsed);
        break;
    case 6:
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(10));
        break;
    case 7:
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(3));
        break;
    case 8:
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(12));
        break;
    case 9:
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(13));
        break;
    case 10:
        m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(11));
        break;
    default:
        break;
    }

    m_unk_180 += dtMs;
}

void CLevel::ShowMessageEx(const char *msgName, int duration, bool flag1, bool persist)
{
    Application *app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_4C;

    int strId = Application::GetInstance()->m_unk_44->GetStringIdFromName(msgName);
    if (persist)
        m_unk_5C = strId;

    if (strId < 0)
    {
        m_unk_5C = -1;
        app = Application::GetInstance();
        app->m_unk_44 = app->m_unk_48;
        return;
    }

    CStrings *strings = Application::GetInstance()->m_unk_44;
    const char *voiceName = reinterpret_cast<const char *>(strings->m_unk_8) +
                            reinterpret_cast<const int *>(strings->m_unk_C)[strId];
    if (voiceName && voiceName[0] != '\0' && voiceName[0] != '-')
    {
        glitch::core::vector3df zero = {0.0f, 0.0f, 0.0f};
        if (VoxSoundManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
        VoxSoundManager::Singleton->Play(voiceName, zero, 0, false);
    }

    bool isSpecialLang = (Application::GetInstance()->m_unk_88 == 1);
    strings = Application::GetInstance()->m_unk_44;
    const char *rawText = reinterpret_cast<const char *>(strings->m_unk_0) +
                          reinterpret_cast<const int *>(strings->m_unk_4)[strId];
    char buf[1024];
    GXCharToChar(buf, rawText, isSpecialLang);

    app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_48;

    FormatMessage(strId, buf);
    m_unk_124 = duration;
    getHud()->ShowTextHint(buf, flag1, persist);
}

void CLevel::ShowMessage(const char *msgName, int duration, glitch::core::vector3df pos, bool is3D)
{
    Application *app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_4C;

    int strId = Application::GetInstance()->m_unk_44->GetStringIdFromName(msgName);
    if (strId >= 0)
    {
        CStrings *strings = Application::GetInstance()->m_unk_44;
        const char *voiceName = reinterpret_cast<const char *>(strings->m_unk_8) +
                                reinterpret_cast<const int *>(strings->m_unk_C)[strId];
        if (voiceName && voiceName[0] != '\0' && voiceName[0] != '-')
        {
            if (VoxSoundManager::Singleton == 0)
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
            VoxSoundManager::Singleton->Play(voiceName, pos, 0, is3D);
            m_unk_38 = voiceName;
        }

        strings = Application::GetInstance()->m_unk_44;
        const char *rawText = reinterpret_cast<const char *>(strings->m_unk_0) +
                              reinterpret_cast<const int *>(strings->m_unk_4)[strId];
        char buf[1024];
        GXCharToChar(buf, rawText, false);

        FormatMessage(strId, buf);
        m_unk_120 = duration;
        getHud()->ShowDialog(buf);
    }

    app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_48;
}

int CLevel::GetRandomSpawnPoint(int team, bool ignoreDistance)
{
    std::vector<int> candidates;
    if (ignoreDistance)
    {
        if (CZonesManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        std::vector<CZone *> &zones = CZonesManager::Singleton->m_unk_24;
        for (unsigned int i = 0; i < zones.size(); ++i)
        {
            std::vector<CSpawnPointObject *> &spawns = zones[i]->m_unk_80;
            for (unsigned int j = 0; j < spawns.size(); ++j)
            {
                if (team == 0 || ((team == 1) == spawns[j]->IsForCops()))
                    candidates.push_back(spawns[j]->m_unk_54);
            }
        }
    }
    else
    {
        int attempt = 0;
        while (candidates.empty() && attempt < 4)
        {
            GetSpawnPointAtADistance(team, static_cast<int>(k_00474f60[attempt]), 300, candidates);
            ++attempt;
        }
    }

    int idx = random(0, static_cast<int>(candidates.size()) - 1);
    return candidates.at(static_cast<unsigned long>(idx));
}
