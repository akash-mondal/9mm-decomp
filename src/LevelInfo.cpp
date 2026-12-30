// The levels of the campaign and of the network game
#include "glitch/ps/PSConstants.h"

struct LevelInfo {
    const char *m_mapPath;
    const char *m_name;
    int m_nameId;
    int m_unk_C; // two texts of the loading screen
    int m_unk_10;
};

namespace {

LevelInfo LevelInfoSP[12] = {
    { "fpp_mission_01.lvc", "DogDayAfternoon", 7, 568, 569 },
    { "pu_mission.lvc", "PoorUrban", 8, 570, 571 },
    { "pu_mission_02.lvc", "PoorUrban2", 9, 572, 573 },
    { "us_level_004.lvc", "Playground", 10, 574, 575 },
    { "nc_mission_01.lvc", "Nightclub", 11, 576, 577 },
    { "di_mission.lvc", "Diner", 12, 578, 579 },
    { "ld_mission.lvc", "LatinoDistrict", 13, 580, 581 },
    { "ps_mission.lvc", "CopStation", 14, 582, 583 },
    { "ps_02_mission.lvc", "CopStation2", 15, 584, 585 },
    { "final_battle_intro.lvc", "MexicoJungle2", 16, 586, 588 },
    { "mexico_jungle.lvc", "MexicoJungle", 17, 587, 590 },
    { "final_battle.lvc", "MexicoJungle2", 18, 589, 592 },
};

LevelInfo LevelInfoMP[4] = {
    { "MP_playground.lvc", "Playground", 38, 596, 597 },
    { "MP_03_pu_mission.lvc", "PoorUrban", 37, 598, 599 },
    { "MP_latinodistrict.lvc", "LatinoDistrict", 733, 729, 730 },
    { "MP_PoliceStation.lvc", "CopStation", 734, 731, 732 },
};

LevelInfo LevelIGMInfoMP[4] = {
    { "MP_playground.lvc", "Playground", 38, 596, 597 },
    { "MP_03_pu_mission.lvc", "PoorUrban", 37, 598, 599 },
    { "MP_latinodistrict.lvc", "LatinoDistrict", 39, 729, 730 },
    { "MP_PoliceStation.lvc", "CopStation", 40, 731, 732 },
};

}

LevelInfo *GetIGMLevelInfoMP(int level)
{
    return &LevelIGMInfoMP[level];
}

LevelInfo *GetLevelInfoMP(int level)
{
    return &LevelInfoMP[level];
}

LevelInfo *GetLevelInfoSP(int level)
{
    return &LevelInfoSP[level];
}
