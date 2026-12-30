#include "game/MPNotifier.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashCharacter.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"

void GXCharToChar(char *, const char *, bool);
char *GetWeaponNotificationIconById(int);

extern const int g_004778c8[];

static void GetLocalizedString(char *out, int index)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(out, strings->m_unk_0 + strings->m_unk_4[index], false);
}

static MpManager *GetMpManager()
{
    if (!MpManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
               "../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

void MPNotifier::Update()
{
    int dt = Application::GetInstance()->m_unk_74;

    if (!m_unk_0.empty()) {
        Notification &front = m_unk_0.front();
        front.m_unk_100 -= dt;
        if (front.m_unk_100 <= 0) {
            m_unk_0.pop();
            if (m_unk_0.empty()) {
                m_unk_78->SetVisible(false);
            } else {
                ShowNotification(m_unk_0.front());
            }
        }
    }

    if (!m_unk_28.empty()) {
        Notification &front = m_unk_28.front();
        front.m_unk_100 -= dt;
        m_unk_7C->SetAlpha(static_cast<float>(front.m_unk_100) / 2500.0f);
        if (front.m_unk_100 <= 0) {
            m_unk_28.pop();
            if (m_unk_28.empty()) {
                m_unk_7C->SetVisible(false);
            } else {
                ShowXPNotification(m_unk_28.front());
            }
        }
    }

    if (!m_unk_50.empty()) {
        KillNotification &front = m_unk_50.front();
        front.m_unk_C -= dt;
        if (front.m_unk_C <= 0) {
            const char *icon = GetWeaponNotificationIconById(front.m_unk_8);
            FlashManager::GetInstance()->SetVisible(icon, false, false);
            FlashManager::GetInstance()->SetVisible("mp_headshot", false, false);
            m_unk_50.pop();
            if (m_unk_50.empty()) {
                m_unk_80->SetVisible(false);
            } else {
                ShowKillNotification(m_unk_50.front());
            }
        }
    }

    if (m_unk_8C != 0) {
        m_unk_8C -= dt;
        m_unk_7C->SetAlpha(static_cast<float>(m_unk_8C) / 6000.0f);
        if (m_unk_8C <= 0) {
            m_unk_8C = 0;
            m_unk_7C->SetVisible(false);
        }
    }
}

int MPNotifier::AddXPNotification(int xp, int flags)
{
    Notification notification;
    notification.m_unk_100 = 2500;
    char *text = reinterpret_cast<char *>(&notification);

    char reason[256];
    memset(reason, 0, sizeof(reason));

    char temp[32];
    char part[32];

    if (flags == 0) {
        memset(temp, 0, sizeof(temp));
        GetLocalizedString(temp, 0x1434 / 4);
        strcat(reason, temp);
    } else {
        if (flags & 1) {
            memset(temp, 0, sizeof(temp));
            GetLocalizedString(temp, 0x1438 / 4);
            strcat(reason, temp);
        } else if (flags & 2) {
            memset(temp, 0, sizeof(temp));
            GetLocalizedString(temp, 0x143c / 4);
            strcat(reason, temp);
        }

        if (flags & 4) {
            if (reason[0] != '\0') {
                strcat(reason, " , ");
            }
            memset(part, 0, sizeof(part));
            GetLocalizedString(part, 0x1444 / 4);
            strcat(reason, part);
            memset(temp, 0, 8);
            MpManager *mp = GetMpManager();
            sprintf(temp, " x%d", mp->m_unk_4510[mp->m_unk_4]->m_unk_44 + 1);
            strcat(reason, temp);
        }

        if (flags & 8) {
            if (reason[0] != '\0') {
                strcat(reason, " , ");
            }
            memset(part, 0, sizeof(part));
            GetLocalizedString(part, 0x1440 / 4);
            strcat(reason, part);
        }
    }

    if (xp != 0) {
        GetLocalizedString(temp, 0xbe4 / 4);
        int lang = Application::GetInstance()->m_unk_88;
        const char *format = (lang != 3 && lang != 8 && lang == 1)
            ? "+ %d %s : %s"
            : "+%d %s: %s";
        sprintf(text, format, xp, temp, reason);
    } else {
        strcpy(text, reason);
    }

    m_unk_28.push(notification);

    MpManager *mp = GetMpManager();
    int currentXp = mp->m_unk_4510[mp->m_unk_4]->m_unk_34;
    if (mp->MP_CheckLevelUp(currentXp - xp, xp)) {
        notification.m_unk_100 = 2500;
        GetLocalizedString(text, 0x1424 / 4);
        m_unk_28.push(notification);
    }

    ShowXPNotification(m_unk_28.front());
    return 0;
}

void MPNotifier::ShowKillerInfo()
{
    MpManager *mp = GetMpManager();
    MpPlayer *killer = mp->m_unk_4510[mp->m_unk_4]->m_unk_20;
    if (!killer) {
        return;
    }

    m_unk_8C = 6000;
    char buffer[256];
    char parts[4][64];
    memset(buffer, 0, sizeof(buffer));
    memset(parts, 0, sizeof(parts));

    GetLocalizedString(parts[0], 0xc5c / 4);
    GetLocalizedString(parts[1], 0xc60 / 4);
    GetLocalizedString(parts[2], 0xc64 / 4);
    GetLocalizedString(parts[3], 0xc68 / 4);

    int level = killer->GetPlayerLevel();
    int playerSlot = killer->m_unk_C;
    MpManager *mp2 = GetMpManager();
    const char *killerName =
        reinterpret_cast<const char *>(mp2->m_playerInfos[playerSlot].m_name);
    sprintf(buffer, "%s %s %s%d%s %s",
            parts[0], killerName, parts[1], level, parts[2], parts[3]);

    m_unk_7C->SetVisible(true);
    m_unk_7C->SetText(buffer, false);
}

void MPNotifier::AddNotification(int playerIndex, int notificationType)
{
    if (playerIndex < 0) {
        return;
    }

    Notification notification;
    notification.m_unk_100 = 2500;
    char *text = reinterpret_cast<char *>(&notification);

    if (notificationType == 0 || notificationType == 5) {
        GetLocalizedString(text, g_004778c8[notificationType]);
    } else {
        char prefix[32];
        char message[256];
        GetLocalizedString(prefix, 0x1218 / 4);
        GetLocalizedString(message, g_004778c8[notificationType]);
        MpManager *mp = GetMpManager();
        const char *playerName =
            reinterpret_cast<const char *>(mp->m_playerInfos[playerIndex].m_name);
        snprintf(text, 256, "%s %s %s", prefix, playerName, message);
    }

    m_unk_0.push(notification);
    ShowNotification(m_unk_0.front());
}
