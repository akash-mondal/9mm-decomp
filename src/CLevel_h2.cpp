#include "game/CLevel.h"
#include "game/CGameProgress.h"
#include "game/CGameSettings.h"
#include "game/MpManager.h"
#include <cstdio>
#include <cstring>

void GetStringForKeycode(char *, int);

namespace {
CGameSettings *MessageSettings()
{
    if (!CGameSettings::Singleton)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 53,
                    "../../src/GameSettings.h");
    return CGameSettings::Singleton;
}
}

int CLevel::FormatMessage(int messageId, char *message)
{
    if (!CGameProgress::Singleton[0])
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 27,
                    "../../src/GameProgress.h");
    if (CGameProgress::Singleton[0]->m_unk_0 != 0)
        return 0;
    if (!MpManager::Singleton)
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                    "../../src/MultiplayerManager/MpManager.h");
    if (MpManager::Singleton->IsMultiplayerGame())
        return 0;

    char format[1024];
    char key[128];
    char otherKey[128];
    std::strcpy(format, message);
    for (unsigned int index = 0; index < std::strlen(format); ++index) {
        if (format[index] == '%' && index < std::strlen(format) - 1 && format[index + 1] == 'S')
            format[index + 1] = 's';
    }
    switch (messageId) {
    case 0x4f: case 0x1d: case 0x1e: case 0x1f: case 0x18: {
        GetStringForKeycode(key, MessageSettings()->m_unk_518);
        glitch::core::stringc movementKeys(key);
        GetStringForKeycode(key, MessageSettings()->m_unk_520);
        movementKeys.append(",");
        movementKeys.append(key);
        GetStringForKeycode(key, MessageSettings()->m_unk_51C);
        movementKeys.append(",");
        movementKeys.append(key);
        GetStringForKeycode(key, MessageSettings()->m_unk_524);
        movementKeys.append(",");
        movementKeys.append(key);
        std::sprintf(message, format, movementKeys.c_str());
        return 0;
    }
    case 0x51: case 0x22:
        GetStringForKeycode(key, MessageSettings()->m_unk_504);
        break;
    case 0x52:
        GetStringForKeycode(key, MessageSettings()->m_unk_4FC);
        break;
    case 0x53:
        GetStringForKeycode(key, MessageSettings()->m_unk_4F0);
        break;
    case 0x54: {
        GetStringForKeycode(key, MessageSettings()->m_unk_4F4);
        GetStringForKeycode(otherKey, MessageSettings()->m_unk_510);
        glitch::core::stringc weaponKeys(otherKey);
        GetStringForKeycode(otherKey, MessageSettings()->m_unk_514);
        weaponKeys.append(",");
        weaponKeys.append(otherKey);
        std::sprintf(message, format, key, weaponKeys.c_str());
        return 0;
    }
    case 0x55: case 0x4c: case 0x21: {
        GetStringForKeycode(key, MessageSettings()->m_unk_4FC);
        GetStringForKeycode(otherKey, MessageSettings()->m_unk_518);
        glitch::core::stringc movementKeys(otherKey);
        GetStringForKeycode(otherKey, MessageSettings()->m_unk_520);
        movementKeys.append(",");
        movementKeys.append(otherKey);
        GetStringForKeycode(otherKey, MessageSettings()->m_unk_51C);
        movementKeys.append(",");
        movementKeys.append(otherKey);
        GetStringForKeycode(otherKey, MessageSettings()->m_unk_524);
        movementKeys.append(",");
        movementKeys.append(otherKey);
        if (messageId == 0x21)
            std::sprintf(message, format, key, movementKeys.c_str());
        else
            std::sprintf(message, format, movementKeys.c_str(), key);
        return 0;
    }
    case 0x56:
        GetStringForKeycode(key, MessageSettings()->m_unk_508);
        break;
    case 0x57:
        GetStringForKeycode(key, MessageSettings()->m_unk_50C);
        break;
    default:
        return 0;
    }
    std::sprintf(message, format, key);
    return 0;
}
