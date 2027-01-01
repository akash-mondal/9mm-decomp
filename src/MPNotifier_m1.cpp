#include "game/MPNotifier.h"
#include "game/Application.h"
#include "game/CStrings.h"
#include "game/FlashCharacter.h"
#include "game/FlashManager.h"
#include "game/MpManager.h"
#include "game/MpPlayer.h"
#include "glitch/core/rect.h"

extern bool Is1024x768Res();

void GXCharToChar(char *, const char *, bool);
char *GetWeaponNotificationIconById(int);

namespace {
const int notification_id[] = { 0x313, 0x312, 0x314, 0x315, 0x316, 0x522, 0x521 };
}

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

void MPNotifier::ShowKillNotification(const MPNotifier::KillNotification &notification)
{
    FlashManager *flash = FlashManager::GetInstance();
    m_unk_80->SetVisible(true);
    const int killerIndex = notification.m_unk_0;
    m_unk_84->SetText(reinterpret_cast<const char *>(GetMpManager()->m_playerInfos[killerIndex].m_name), false);
    const int victimIndex = notification.m_unk_4;
    m_unk_88->SetText(reinterpret_cast<const char *>(GetMpManager()->m_playerInfos[victimIndex].m_name), false);

    if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 6) {
        static const int CorrectionsArray[] = { 15, 15, 15, 15, 15, 9, 8, 8, 15, 15 };
        const char *killerFieldName = m_unk_84->GetName();
        if (FlashManager::GetInstance()->NeedSpillOutCorrection(killerFieldName)) {
            const int maxLen = CorrectionsArray[Application::GetInstance()->m_unk_88];
            const std::string ellipsis("...");
            const std::string killerName(reinterpret_cast<const char *>(GetMpManager()->m_playerInfos[notification.m_unk_0].m_name));
            const char *nameArg = m_unk_84->GetName();
            FlashManager::GetInstance()->CorrectTextFieldSpillOut(nameArg, killerName, ellipsis, maxLen);
        } else {
            const char *victimFieldName = m_unk_88->GetName();
            if (FlashManager::GetInstance()->NeedSpillOutCorrection(victimFieldName)) {
                const int maxLen = CorrectionsArray[Application::GetInstance()->m_unk_88];
                const std::string ellipsis("...");
                const std::string victimName(reinterpret_cast<const char *>(GetMpManager()->m_playerInfos[notification.m_unk_4].m_name));
                const char *nameArg = m_unk_88->GetName();
                FlashManager::GetInstance()->CorrectTextFieldSpillOut(nameArg, victimName, ellipsis, maxLen);
            }
        }
    }

    const char *icon = notification.m_unk_10 ? "mp_headshot" : GetWeaponNotificationIconById(notification.m_unk_8);
    flash->SetVisible(icon, true, false);

    glitch::core::recti bounds(0, 0, 0, 0);
    int posX = 0;
    int posY = 0;
    const float scaleX = flash->m_unk_B4;

    m_unk_84->GetBounds(bounds);
    const int killerLeft = bounds.UpperLeftCorner.X;
    int textWidth = static_cast<int>(static_cast<float>(m_unk_84->GetTextWidth() * 2) / scaleX);
    if (Is1024x768Res()) {
        textWidth = static_cast<int>(static_cast<float>(textWidth) * 1.1f);
    }

    flash->GetBounds(bounds, icon);
    const int iconLeft = bounds.UpperLeftCorner.X;
    const int iconRight = bounds.LowerRightCorner.X;

    flash->GetPosition(icon, posX, posY);
    flash->SetPosition(icon, (killerLeft - iconLeft) + textWidth + posX + 5, posY);

    flash->GetBounds(bounds, icon);
    const int newIconLeft = bounds.UpperLeftCorner.X;
    m_unk_88->GetBounds(bounds);
    const int victimLeft = bounds.UpperLeftCorner.X;
    m_unk_88->GetPosition(posX, posY);
    m_unk_88->SetPosition(newIconLeft + iconRight + 5 + posX - iconLeft - victimLeft, posY);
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
        CStrings *s = Application::GetInstance()->m_unk_44;
        GXCharToChar(temp, s->m_unk_0 + s->m_unk_4[0x1434 / 4], false);
        strcat(reason, temp);
    } else {
        if (flags & 1) {
            memset(temp, 0, sizeof(temp));
            CStrings *s = Application::GetInstance()->m_unk_44;
            GXCharToChar(temp, s->m_unk_0 + s->m_unk_4[0x1438 / 4], false);
            strcat(reason, temp);
        } else if (flags & 2) {
            memset(temp, 0, sizeof(temp));
            CStrings *s = Application::GetInstance()->m_unk_44;
            GXCharToChar(temp, s->m_unk_0 + s->m_unk_4[0x143c / 4], false);
            strcat(reason, temp);
        }

        if (flags & 4) {
            if (reason[0] != '\0') {
                strcat(reason, " , ");
            }
            memset(part, 0, sizeof(part));
            CStrings *s = Application::GetInstance()->m_unk_44;
            GXCharToChar(part, s->m_unk_0 + s->m_unk_4[0x1444 / 4], false);
            strcat(reason, part);
            MpManager *mp = GetMpManager();
            sprintf(temp, " x%d", mp->m_unk_4510[mp->m_unk_4]->m_unk_44 + 1);
            memset(temp, 0, 8);
            strcat(reason, temp);
        }

        if (flags & 8) {
            if (reason[0] != '\0') {
                strcat(reason, " , ");
            }
            memset(part, 0, sizeof(part));
            CStrings *s = Application::GetInstance()->m_unk_44;
            GXCharToChar(part, s->m_unk_0 + s->m_unk_4[0x1440 / 4], false);
            strcat(reason, part);
        }
    }

    if (xp != 0) {
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(temp, strings->m_unk_0 + strings->m_unk_4[0xbe4 / 4], false);
        int lang = Application::GetInstance()->m_unk_88;
        const char *format = (lang != 3 && lang != 8 && lang != 1)
            ? "+%d %s: %s"
            : "+ %d %s : %s";
        sprintf(text, format, xp, temp, reason);
    }

    m_unk_28.push(notification);

    MpManager *mp = GetMpManager();
    int currentXp = mp->m_unk_4510[mp->m_unk_4]->m_unk_34;
    if (mp->MP_CheckLevelUp(currentXp - xp, xp)) {
        notification.m_unk_100 = 2500;
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[0x1424 / 4], false);
        m_unk_28.push(notification);
    }

    ShowXPNotification(m_unk_28.front());
    return 0;
}

static inline MpManager *GetMpManagerRaw()
{
    if (!**reinterpret_cast<MpManager ***>(0x514668))
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 110, SOURCE_ROOT "../../src/MultiplayerManager/MpManager.h");
    return **reinterpret_cast<MpManager ***>(0x514668);
}

static inline const char *GetStringInl(int id)
{
    CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

void MPNotifier::ShowKillerInfo()
{
    MpManager *mp = GetMpManagerRaw();
    MpPlayer *killer = mp->m_unk_4510[mp->m_unk_4]->m_unk_20;
    if (!killer) {
        return;
    }

    m_unk_8C = 6000;
    char buffer[256];
    char parts[4][64];
    memset(buffer, 0, sizeof(buffer));
    memset(parts, 0, sizeof(parts));

    {
        CStrings *cs = Application::GetInstance()->m_unk_44;
        GXCharToChar(parts[0], cs->m_unk_0 + cs->m_unk_4[0xc5c / 4], false);
    }
    {
        CStrings *cs = Application::GetInstance()->m_unk_44;
        GXCharToChar(parts[1], cs->m_unk_0 + cs->m_unk_4[0xc60 / 4], false);
    }
    {
        CStrings *cs = Application::GetInstance()->m_unk_44;
        GXCharToChar(parts[2], cs->m_unk_0 + cs->m_unk_4[0xc64 / 4], false);
    }
    {
        CStrings *cs = Application::GetInstance()->m_unk_44;
        GXCharToChar(parts[3], cs->m_unk_0 + cs->m_unk_4[0xc68 / 4], false);
    }

    int level = killer->GetPlayerLevel();
    MpManager *mp2 = GetMpManagerRaw();
    int playerSlot = killer->m_unk_C;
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
        const int id = notification_id[notificationType];
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[id], false);
    } else {
        char prefix[32];
        char message[256];
        CStrings *strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(prefix, strings->m_unk_0 + strings->m_unk_4[0x1218 / 4], false);
        const int id = notification_id[notificationType];
        strings = Application::GetInstance()->m_unk_44;
        GXCharToChar(message, strings->m_unk_0 + strings->m_unk_4[id], false);
        MpManager *mp = GetMpManager();
        const char *playerName =
            reinterpret_cast<const char *>(mp->m_playerInfos[playerIndex].m_name);
        snprintf(text, 256, "%s %s %s", prefix, playerName, message);
    }

    m_unk_0.push(notification);
    ShowNotification(m_unk_0.front());
}
