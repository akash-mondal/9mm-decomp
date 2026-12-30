// Menus/MainMenuHelpScrn_h1.cpp
#include "Menus/MainMenuHelpScrn.h"
#include "game/CGameSettings.h"
extern void GetStringForKeycode(char *, int);
#include <cstdio>
#include <cstring>
#include <string>


namespace Menus {

int MainMenuHelpScrn::FormatHelpString(char *text, int row, int column)
{
    char format[1024];

    int secondKey = m_unk_118[row][column];
    strcpy(format, text);

    switch (m_unk_118[row][0]) {
    case 0x4a4:
        if (secondKey == 0x4a5) {
            char keyName[32];
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(keyName, CGameSettings::Singleton->m_unk_4F0);
            sprintf(text, format, keyName);
        } else if (secondKey == 0x4a7) {
            char keyName[32];
            char alternateKeyName[32];
            char thirdKeyName[32];
            char fourthKeyName[32];
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(keyName, CGameSettings::Singleton->m_unk_504);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(alternateKeyName, CGameSettings::Singleton->m_unk_4F4);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(thirdKeyName, CGameSettings::Singleton->m_unk_510);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(fourthKeyName, CGameSettings::Singleton->m_unk_514);
            glitch::core::stringc keys(thirdKeyName);
            keys += ",";
            keys += fourthKeyName;
            sprintf(text, format, keyName, alternateKeyName, keys.c_str());
        }
        break;

    case 0x4ac:
        if (secondKey == 0x4ad) {
            char keyName[32];
            char alternateKeyName[32];
            char thirdKeyName[32];
            char fourthKeyName[32];
            char fifthKeyName[32];
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(keyName, CGameSettings::Singleton->m_unk_4FC);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(alternateKeyName, CGameSettings::Singleton->m_unk_518);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(thirdKeyName, CGameSettings::Singleton->m_unk_520);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(fourthKeyName, CGameSettings::Singleton->m_unk_51C);
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(fifthKeyName, CGameSettings::Singleton->m_unk_524);
            glitch::core::stringc keys(alternateKeyName);
            keys += ",";
            keys += thirdKeyName;
            keys += ",";
            keys += fourthKeyName;
            keys += ",";
            keys += fifthKeyName;
            sprintf(text, format, keyName, keyName, keys.c_str());
        }
        break;

    case 0x4c0:
        if (secondKey == 0x4c1) {
            char keyName[32];
            if (!CGameSettings::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "../../src/GameSettings.h");
            }
            GetStringForKeycode(keyName, CGameSettings::Singleton->m_unk_500);
            sprintf(text, format, keyName);
        }
        break;

    case 0x4e5:
        if (secondKey == 0x4e6) {
            char keyName[32];
            GetStringForKeycode(keyName, 0x1b);
            sprintf(text, format, keyName);
        }
        break;
    }

    return 0;
}

__attribute__((optnone)) void MainMenuHelpScrn::InitHelpMessages()
{
    std::vector<int> row;

    row.push_back(0x4a4);
    row.push_back(0x4a5);
    row.push_back(0x4a7);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4a8);
    row.push_back(0x4a9);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4ac);
    row.push_back(0x4ad);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4ae);
    row.push_back(0x4af);
    row.push_back(0x4b0);
    row.push_back(0x4b1);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4b2);
    row.push_back(0x4b3);
    row.push_back(0x4b4);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4b5);
    row.push_back(0x4b6);
    row.push_back(0x4b7);
    row.push_back(0x4b8);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4b9);
    row.push_back(0x4ba);
    row.push_back(0x4bb);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4bc);
    row.push_back(0x4bd);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4be);
    row.push_back(0x4bf);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4c0);
    row.push_back(0x4c1);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4c2);
    row.push_back(0x4c3);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4c6);
    row.push_back(0x4c7);
    row.push_back(0x4c8);
    row.push_back(0x4c9);
    row.push_back(0x4ca);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4cb);
    row.push_back(0x4cc);
    row.push_back(0x4cd);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4ce);
    row.push_back(0x4cf);
    row.push_back(0x4d0);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4ce);
    row.push_back(0x4d1);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4d2);
    row.push_back(0x4d3);
    row.push_back(0x4d4);
    row.push_back(0x4d5);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4d6);
    row.push_back(0x4d7);
    row.push_back(0x4d8);
    row.push_back(0x4d9);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4da);
    row.push_back(0x4db);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4dc);
    row.push_back(0x4dd);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4de);
    row.push_back(0x4df);
    row.push_back(0x4e0);
    row.push_back(0x4e1);
    row.push_back(0x4e2);
    row.push_back(0x4e3);
    row.push_back(0x4e4);
    m_unk_118.push_back(row);

    row.clear();
    row.push_back(0x4e5);
    row.push_back(0x4e6);
    row.push_back(0x4e7);
    row.push_back(0x4e8);
    m_unk_118.push_back(row);
}

} // namespace Menus
