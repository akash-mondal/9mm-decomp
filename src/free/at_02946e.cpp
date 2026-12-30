#include "game/Application.h"
#include "game/MpManager.h"
#include "gameswf/tu_file.h"
#include "gameswf/tu_string.h"
#include <cstdio>
#include <cstring>

extern gameswf::tu_string GetConfigValue(const char *key, const char *defaultVal);

static MpManager *GetMpManager()
{
    if (MpManager::Singleton == 0) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/MultiplayerManager/MpManager.h");
    }
    return MpManager::Singleton;
}

static bool StringsEqual(const char *a, const char *b)
{
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return *a == *b;
}

bool get_fontfile(const char *fontName, bool bold, bool italic, char *outPath, int)
{
    int lang = Application::GetInstance()->m_unk_88;

    if ((lang >= 5 && lang <= 7) || lang == 9) {
        if (StringsEqual(fontName, "Lane A") ||
            StringsEqual(fontName, "Uptown") ||
            StringsEqual(fontName, "Blue Highway") ||
            StringsEqual(fontName, "Data Control") ||
            StringsEqual(fontName, "Downcome") ||
            (lang == 9 && StringsEqual(fontName, "Daniel")) ||
            (GetMpManager()->IsMultiplayerGame() && lang >= 6 && lang <= 7)) {
            if (lang == 5) {
                fontName = "NewRodinPro-B";
            } else if (lang == 6) {
                fontName = "NanumGothic";
            } else if (lang == 7) {
                fontName = "wqy-zenhei";
            } else if (lang == 9) {
                fontName = "Arial";
            }
        }
    }

    const char *suffix;
    if (bold) {
        suffix = italic ? "BI" : "B";
    } else {
        suffix = italic ? "I" : "";
    }

    gameswf::tu_string workingFolder = GetConfigValue("WorkingFolder", "./");
    const char *folder = workingFolder.m_unk_0[0] == '\xff'
        ? workingFolder.m_unk_C
        : &workingFolder.m_unk_0[1];

    std::sprintf(outPath, "%s/%s%s.ttf", folder, fontName, suffix);

    gameswf::tu_file file(outPath, "rb");
    if (!file.m_unk_0) {
        std::printf("assert %s failed(%d) %s\n", "false", 171,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/gameswf_impl.cpp");
    }

    return true;
}
