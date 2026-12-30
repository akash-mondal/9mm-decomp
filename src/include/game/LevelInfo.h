#pragma once
#include "std.h"

// one level of the campaign or of the multiplayer game
struct LevelInfo {
    const char *m_mapPath;
    const char *m_name;
    int m_nameId;
    int m_unk_C; // two texts of the loading screen
    int m_unk_10;
};
LevelInfo *GetLevelInfoSP(int level);
