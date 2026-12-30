#include "game/Application.h"
#include "functions.h"
#include "globals.h"
#include "game/CGameSettings.h"

bool Application::Save(const char *text)
{
    return SaveCheckPoint();
}

bool Application::Load()
{
    if (ExistsCheckPointSave()) {
        return LoadCheckPoint();
    }
    return 0;
}

void Application::SetGamepadId(long value)
{
    m_unk_B0 = value;
    CGameSettings **gameSettings = static_cast<CGameSettings **>(&CGameSettings::Singleton);
    if (value == -1) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameSettings.h");
        }
        (*gameSettings)->m_unk_78 = -1;
        return;
    }
    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameSettings.h");
    }
    (*gameSettings)->InitGamepad();
}
