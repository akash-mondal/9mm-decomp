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

static inline const char *GetString(int id)
{
    const CStrings *strings = Application::GetInstance()->m_unk_44;
    return strings->m_unk_0 + strings->m_unk_4[id];
}

static inline const char *GetPlayerName(int index)
{
    return reinterpret_cast<const char *>(MpManager::GetInstance()->m_playerInfos[index].m_name);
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
    m_unk_84->SetText(GetPlayerName(notification.m_unk_0), false);
    m_unk_88->SetText(GetPlayerName(notification.m_unk_4), false);

    if (Application::GetInstance()->m_unk_88 == 5 || Application::GetInstance()->m_unk_88 == 6) {
        static const int CorrectionsArray[] = { 15, 15, 15, 15, 15, 9, 8, 8, 15, 15 };
        if (FlashManager::GetInstance()->NeedSpillOutCorrection(m_unk_84->GetName())) {
            FlashManager::GetInstance()->CorrectTextFieldSpillOut(m_unk_84->GetName(), GetPlayerName(notification.m_unk_0), "...", CorrectionsArray[Application::GetInstance()->m_unk_88]);
        }
        if (FlashManager::GetInstance()->NeedSpillOutCorrection(m_unk_88->GetName())) {
            FlashManager::GetInstance()->CorrectTextFieldSpillOut(m_unk_88->GetName(), GetPlayerName(notification.m_unk_4), "...", CorrectionsArray[Application::GetInstance()->m_unk_88]);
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

void MPNotifier::AddXPNotification(int xp, int flags)
{
    Notification notification;
    notification.m_unk_100 = 2500;

    char reason[256];
    memset(reason, 0, sizeof(reason));

    if (flags == 0) {
        char part[32] = { 0 };
        GXCharToChar(part, GetString(0x50d), false);
        strcat(reason, part);
    } else {
        if ((flags & 1) || (flags & 2)) {
            if (flags & 1) {
                char part[32] = { 0 };
                GXCharToChar(part, GetString(0x50e), false);
                strcat(reason, part);
            } else {
                char part[32] = { 0 };
                GXCharToChar(part, GetString(0x50f), false);
                strcat(reason, part);
            }
        }
        if (flags & 4) {
            if (reason[0] != '\0') {
                strcat(reason, " , ");
            }
            char part[32] = { 0 };
            GXCharToChar(part, GetString(0x511), false);
            strcat(reason, part);
            char count[8] = { 0 };
            const MpManager *manager = MpManager::GetInstance();
            sprintf(count, " x%d", manager->m_unk_4510[manager->m_unk_4]->m_unk_44 + 1);
            strcat(reason, count);
        }
        if (flags & 8) {
            if (reason[0] != '\0') {
                strcat(reason, " , ");
            }
            char part[32] = { 0 };
            GXCharToChar(part, GetString(0x510), false);
            strcat(reason, part);
        }
    }

    if (xp == 0) {
        strcpy(notification.m_text, reason);
    } else {
        char label[16];
        GXCharToChar(label, GetString(0x2f9), false);
        const int language = Application::GetInstance()->m_unk_88;
        if (language != 3 && language != 8 && language == 1) {
            sprintf(notification.m_text, "+ %d %s : %s", xp, label, reason);
        } else {
            sprintf(notification.m_text, "+%d %s: %s", xp, label, reason);
        }
    }

    m_unk_28.push(notification);

    MpManager *manager = MpManager::GetInstance();
    if (manager->MP_CheckLevelUp(manager->m_unk_4510[manager->m_unk_4]->m_unk_34 - xp, xp)) {
        notification.m_unk_100 = 2500;
        GXCharToChar(notification.m_text, GetString(0x509), false);
        m_unk_28.push(notification);
    }

    ShowXPNotification(m_unk_28.front());
}

void MPNotifier::ShowKillerInfo()
{
    MpManager *manager = MpManager::GetInstance();
    MpPlayer *killer = manager->m_unk_4510[manager->m_unk_4]->m_unk_20;
    if (!killer) {
        return;
    }

    m_unk_8C = 6000;
    char buffer[256];
    char parts[4][64];
    memset(buffer, 0, sizeof(buffer));
    memset(parts, 0, sizeof(parts));

    GXCharToChar(parts[0], GetString(0x317), false);
    GXCharToChar(parts[1], GetString(0x318), false);
    GXCharToChar(parts[2], GetString(0x319), false);
    GXCharToChar(parts[3], GetString(0x31a), false);

    sprintf(buffer, "%s %s %s%d%s %s",
            parts[0], GetPlayerName(killer->m_unk_C), parts[1], killer->GetPlayerLevel(), parts[2], parts[3]);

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

    if (notificationType == 0 || notificationType == 5) {
        GXCharToChar(notification.m_text, GetString(notification_id[notificationType]), false);
    } else {
        char prefix[32];
        char message[256];
        GXCharToChar(prefix, GetString(0x486), false);
        GXCharToChar(message, GetString(notification_id[notificationType]), false);
        snprintf(notification.m_text, sizeof(notification.m_text), "%s %s %s", prefix, GetPlayerName(playerIndex), message);
    }

    m_unk_0.push(notification);
    ShowNotification(m_unk_0.front());
}
