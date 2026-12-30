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
static const float MIN_ENEMY_SPAWN_DISTANCE[4] = {2500.0f, 1500.0f, 700.0f, 300.0f};

void CLevel::UpdatePostEffect(int dtMs)
{
    if (m_unk_17C == -1)
        return;

    float elapsed = static_cast<float>(m_unk_180) * 0.001f;
    if (m_unk_17C == 0)
        UpdatePostEffect_Hurt(elapsed, false);
    else if (m_unk_17C == 1)
        UpdatePostEffect_Hurt(elapsed, true);
    else if (m_unk_17C == 2)
        UpdatePostEffect_Flash(elapsed);
    else if (m_unk_17C == 3)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_7);
        reinterpret_cast<PostEffects::EffectParamLens *>(m_postEffects->m_unk_C[7])->m_unk_C = 1.6f;
    }
    else if (m_unk_17C == 4)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(PostEffects::EPOST_EFFECTS_8);
    }
    else if (m_unk_17C == 5)
        UpdatePostEffect_Shock(elapsed);
    else if (m_unk_17C == 6)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(10));
    }
    else if (m_unk_17C == 7)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(3));
    }
    else if (m_unk_17C == 8)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(12));
    }
    else if (m_unk_17C == 9)
    {
        if (elapsed == 0.0f)
            m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(13));
    }
    else if (m_unk_17C == 10)
        m_postEffects->ActivateEffect(static_cast<PostEffects::EPostEffects>(11));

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

    int isSpecialLang = (Application::GetInstance()->m_unk_88 == 1);
    strings = Application::GetInstance()->m_unk_44;
    const char *rawText = reinterpret_cast<const char *>(strings->m_unk_0) +
                          reinterpret_cast<const int *>(strings->m_unk_4)[strId];
    char buf[1024];
    GXCharToChar(buf, rawText, isSpecialLang);

    app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_48;

    FormatMessage(strId, buf);
    m_unk_124 = duration;
    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowTextHint(buf, flag1, persist);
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
            if (!VoxSoundManager::Singleton)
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
        static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowDialog(buf);
    }

    app = Application::GetInstance();
    app->m_unk_44 = app->m_unk_48;
}

int CLevel::GetRandomSpawnPoint(int team, bool ignoreDistance)
{
    std::vector<int> candidates;
    int attempt = 0;
    if (ignoreDistance)
    {
        if (!CZonesManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
        CZonesManager *manager = CZonesManager::Singleton;
        for (std::vector<CZone *>::iterator i = manager->m_unk_24.begin(); i != manager->m_unk_24.end(); ++i)
        {
            CZone *zone = *i;
            for (std::vector<CSpawnPointObject *>::iterator j = zone->m_unk_80.begin();
                 j != zone->m_unk_80.end(); ++j)
            {
                if (team == 0 || ((team == 1) == (*j)->IsForCops()))
                {
                    int spawnId = (*j)->m_unk_54;
                    candidates.push_back(spawnId);
                }
            }
        }
    }
    else
    {
        while (candidates.empty() && attempt < 4)
        {
            GetSpawnPointAtADistance(team, static_cast<int>(MIN_ENEMY_SPAWN_DISTANCE[attempt]), 300, candidates);
            ++attempt;
        }
    }

    int idx = random(0, static_cast<int>(candidates.size()) - 1);
    return candidates.at(static_cast<unsigned long>(idx));
}
