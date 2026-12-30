#include "game/Application.h"
#include "functions.h"
#include "globals.h"

void Application::SetOrientation(glitch::video::E_ORIENTATION value)
{
}

void Application::UnloadLevelStrings()
{
    if (m_unk_4C) {
        m_unk_4C->FreeMemory();
    }
}

void Application::UpdateLeftHanded()
{
}

int Application::GetLevelIndexSP(const char *text)
{
    int i = 0;
    while (i != 0xc) {
        char *s2 = *reinterpret_cast<char **>(GetLevelInfoSP(i));
        if (!strcmp(text, s2)) {
            return i;
        }
        i += 1;
    }
    return -1;
}

const char *Application::GetLanguageShortName(int value)
{
    switch (value) {
    case 1:
        return "FR";
    case 2:
        return "DE";
    case 3:
        return "IT";
    case 4:
        return "SP";
    case 5:
        return "JP";
    case 6:
        return "KR";
    case 7:
        return "CN";
    case 8:
        return "BR";
    default:
        return "EN";
    }
}

const char *Application::GetLanguageCode(int value)
{
    switch (value) {
    case 1:
        return "fr";
    case 2:
        return "de";
    case 3:
        return "it";
    case 4:
        return "es";
    case 5:
        return "ja";
    case 6:
        return "ko";
    case 7:
        return "zh";
    case 8:
        return "pt";
    default:
        return "en";
    }
}
