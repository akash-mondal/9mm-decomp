#include "Menus/MpChangeNick.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/MpProfile.h"

extern void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_001aad58();
#define GetFlashEventManager fn_001aad58

static inline void AssertMpProfile(bool condition)
{
    if (!condition) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
               "../../src/MultiplayerManager/MpProfile.h");
    }
}

namespace Menus {

void MpChangeNick::inputNickName(int keycode)
{
    bool isValid =
        (keycode >= 'A' && keycode <= 'Z') ||
        (keycode >= 'a' && keycode <= 'z') ||
        (keycode >= '0' && keycode <= '9') ||
        keycode == 0x7f || keycode == '.' || keycode == '_' || keycode == '-';
    if (!isValid) {
        return;
    }

    if (keycode == 0x7f) {
        if (m_unk_114 != 0) {
            char tmp[32] = "";
            std::strncat(tmp, reinterpret_cast<char *>(&m_unk_114),
                         std::strlen(reinterpret_cast<char *>(&m_unk_114)) - 1);
            std::strcpy(reinterpret_cast<char *>(&m_unk_114), tmp);
        }
    } else if (std::strlen(reinterpret_cast<char *>(&m_unk_114)) <= 0xf) {
        char ch[32];
        std::sprintf(ch, "%c", keycode);
        std::strcat(reinterpret_cast<char *>(&m_unk_114), ch);
    }

    char display[17] = "";
    std::strcpy(display, reinterpret_cast<char *>(&m_unk_114));
    if (std::strlen(display) <= 0xf) {
        std::strcat(display, "_");
    }

    m_unk_C4.SetText(display, true);
    m_unk_C4.SetVisible(true);
}

void MpChangeNick::LostFocus()
{
    MenuState::LostFocus();
    m_unk_C4.SetVisible(false);

    unsigned char *nick = &m_unk_114;
    if (2 <= std::strlen(reinterpret_cast<char *>(nick))) {
        MpProfile *profile = MpProfile::Singleton;
        if (!profile) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        std::strcpy(MpProfile::Singleton->pad_0,
                    reinterpret_cast<char *>(nick));
    } else {
        AssertMpProfile(MpProfile::Singleton != NULL);
        if (std::char_traits<char>::length(MpProfile::Singleton->pad_0) <= 1) {
            AssertMpProfile(MpProfile::Singleton != NULL);
            strcpy(MpProfile::Singleton->pad_0, "Player");
        }
    }

    AssertMpProfile(MpProfile::Singleton != NULL);
    MpProfile::Singleton->SaveProfile(false);

    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

}
