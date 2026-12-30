#include "Menus/MpChangeNick.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/CStrings.h"
#include "game/FlashEventManager.h"
#include "game/MpProfile.h"

extern void GXCharToChar(char *, const char *, bool);
extern FlashEventManager *fn_001aad58();
#define GetFlashEventManager fn_001aad58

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

    char *nick = reinterpret_cast<char *>(&m_unk_114);
    if (keycode == 0x7f) {
        if (m_unk_114 != 0) {
            char tmp[32] = "";
            std::strncat(tmp, nick, std::strlen(nick) - 1);
            std::strcpy(nick, tmp);
        }
    } else if (std::strlen(nick) <= 0xf) {
        char ch[32];
        std::sprintf(ch, "%c", keycode);
        std::strcat(nick, ch);
    }

    char display[17] = "";
    std::strcpy(display, nick);
    if (std::strlen(display) <= 0xf) {
        size_t len = std::strlen(display);
        display[len] = '_';
        display[len + 1] = '\0';
    }

    m_unk_C4.SetText(display, true);
    m_unk_C4.SetVisible(true);
}

void MpChangeNick::LostFocus()
{
    MenuState::LostFocus();
    m_unk_C4.SetVisible(false);

    char *nick = reinterpret_cast<char *>(&m_unk_114);
    if (std::strlen(nick) >= 2) {
        if (!MpProfile::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        std::strcpy(MpProfile::Singleton->pad_0, nick);
    } else {
        if (!MpProfile::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
                   "../../src/MultiplayerManager/MpProfile.h");
        }
        if (std::strlen(MpProfile::Singleton->pad_0) <= 1) {
            std::strcpy(MpProfile::Singleton->pad_0, "Player");
        }
    }

    if (!MpProfile::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x11,
               "../../src/MultiplayerManager/MpProfile.h");
    }
    MpProfile::Singleton->SaveProfile(false);

    GetFlashEventManager()->RemoveAllObjects();
    GetFlashEventManager()->SetHandler(NULL);
}

}
