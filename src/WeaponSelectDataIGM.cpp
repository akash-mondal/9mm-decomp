// The weapons and skills of the weapon menu, in the order in which it shows them
#include "glitch/ps/PSConstants.h"
#include <stdio.h>
#include <string>

struct SWeaponSelectData {
    std::string m_unk_0; // the big picture
    std::string m_unk_4; // the small picture
    std::string m_unk_8; // the icon in the kill messages
    int m_unk_C;
    int m_unk_10;
    int m_unk_14;
    int m_unk_18;
    int m_unk_1C;
    int m_unk_20; // id of the weapon
    int m_unk_24; // number of the item in the shop
};

struct SSkillData {
    std::string m_unk_0;
    std::string m_unk_4;
    int m_unk_8;
    int m_unk_C;
    int m_unk_10;
    int m_unk_14; // number of the item in the shop
    int m_unk_18; // text that says what must be bought first, or -1
};

SWeaponSelectData PrimWeaponsDataIGM[16] = {
    { "big_primary_remington_igm", "small_primary_remington_igm", "mp_remington", 633, 665, 666, 667, 668, 5026, 50 },
    { "big_primary_mp5sd_igm", "small_primary_mp5sd_igm", "mp_mp5sd", 639, 689, 690, 691, 692, 9149, 48 },
    { "big_primary_benelli_igm", "small_primary_benelli_igm", "mp_benelli", 635, 673, 674, 675, 676, 9105, 44 },
    { "big_primary_ak47_igm", "small_primary_ak47_igm", "mp_ak47", 641, 697, 698, 699, 700, 9151, 32 },
    { "big_primary_mp5k_igm", "small_primary_mp5k_igm", "mp_mp5k", 637, 681, 682, 683, 684, 9070, 47 },
    { "big_primary_mp7_igm", "small_primary_mp7_igm", "mp_mp7", 640, 693, 694, 695, 696, 9150, 49 },
    { "big_primary_g36_igm", "small_primary_g36_igm", "mp_g36", 642, 701, 702, 703, 704, 9152, 40 },
    { "big_primary_armsel_igm", "small_primary_armsel_igm", "mp_armsel", 636, 677, 678, 679, 680, 9147, 53 },
    { "big_primary_steyr_golden_igm", "small_primary_steyr_golden_igm", "mp_steyr", 638, 685, 686, 687, 688, 9104, 52 },
    { "big_primary_m4a1_igm", "small_primary_m4a1_igm", "mp_m4a1", 643, 705, 706, 707, 708, 9090, 45 },
    { "big_primary_mp5k_akimbo_igm", "small_primary_mp5k_akimbo_igm", "mp_mp5k_akimbo", 917, 1325, 682, 683, 1319, 9127, 36 },
    { "big_primary_aksu47_igm", "small_primary_aksu47_igm", "mp_aksu47", 644, 709, 710, 711, 712, 9153, 41 },
    { "big_primary_steyr_igm", "small_primary_steyr_igm", "mp_steyr", 645, 713, 714, 715, 716, 9148, 43 },
    { "big_primary_steyr_akimbo_igm", "small_primary_steyr_akimbo_igm", "mp_steyr_akimbo", 918, 1326, 686, 687, 1320, 9157, 38 },
    { "big_primary_sniper_igm", "small_primary_sniper_igm", "mp_sniper", 648, 725, 726, 727, 728, 9120, 39 },
    { "big_primary_rpg_igm", "small_primary_rpg_igm", "mp_rpg", 647, 721, 722, 723, 724, 9121, 30 },
};

SWeaponSelectData SecWeaponsDataIGM[8] = {
    { "big_secondary_beretta_igm", "small_secondary_beretta_igm", "mp_berreta", 627, 649, 650, 651, 652, 9053, 31 },
    { "big_secondary_usp_igm", "small_secondary_usp_igm", "mp_usp", 628, 653, 654, 655, 656, 9102, 46 },
    { "big_secondary_beretta_akimbo_igm", "small_secondary_beretta_akimbo_igm", "mp_beretta_akimbo", 913, 1321, 650, 651, 1315, 9118, 33 },
    { "big_secondary_taurus_igm", "small_secondary_taurus_igm", "mp_taurus", 629, 657, 658, 659, 660, 9103, 51 },
    { "big_secondary_usp_akimbo_igm", "small_secondary_usp_akimbo_igm", "mp_usp_akimbo", 914, 1322, 654, 655, 1316, 9154, 35 },
    { "big_secondary_deagle_igm", "small_secondary_deagle_igm", "mp_deagle", 630, 661, 662, 663, 664, 5025, 42 },
    { "big_secondary_taurus_akimbo_igm", "small_secondary_taurus_akimbo_igm", "mp_taurus_akimbo", 915, 1323, 658, 659, 1317, 9155, 37 },
    { "big_secondary_deagle_akimbo_igm", "small_secondary_deagle_akimbo_igm", "mp_deagle_akimbo", 916, 1324, 662, 663, 1318, 9156, 34 },
};

SSkillData SkillDataIGM[19] = {
    { "big_skill_noskill_igm", "small_noskill_igm", 1160, 1161, 0, -1, -1 },
    { "big_skill_vest1_igm", "small_skill_vest1_igm", 861, 892, 16, 0, -1 },
    { "big_skill_vest2_igm", "small_skill_vest2_igm", 863, 894, 17, 2, -1 },
    { "big_skill_vest3_igm", "small_skill_vest3_igm", 865, 896, 18, 4, -1 },
    { "big_skill_run1_igm", "small_skill_run1_igm", 935, 936, 13, 66, -1 },
    { "big_skill_run2_igm", "small_skill_run2_igm", 937, 938, 14, 67, 939 },
    { "big_skill_run3_igm", "small_skill_run3_igm", 940, 941, 15, 68, 942 },
    { "big_skill_shoot1_igm", "small_skill_shoot1_igm", 919, 920, 10, 63, -1 },
    { "big_skill_shoot2_igm", "small_skill_shoot2_igm", 921, 922, 11, 64, 923 },
    { "big_skill_shoot3_igm", "small_skill_shoot3_igm", 924, 925, 12, 65, 926 },
    { "big_skill_clip1_igm", "small_skill_clip1_igm", 951, 952, 4, 57, -1 },
    { "big_skill_clip2_igm", "small_skill_clip2_igm", 953, 954, 5, 58, 955 },
    { "big_skill_clip3_igm", "small_skill_clip3_igm", 956, 957, 6, 59, 958 },
    { "big_skill_health1_igm", "small_skill_health1_igm", 943, 944, 1, 54, -1 },
    { "big_skill_health2_igm", "small_skill_health2_igm", 945, 946, 2, 55, 947 },
    { "big_skill_health3_igm", "small_skill_health3_igm", 948, 949, 3, 56, 950 },
    { "big_skill_walk1_igm", "small_skill_walk1_igm", 927, 928, 7, 60, -1 },
    { "big_skill_walk2_igm", "small_skill_walk2_igm", 929, 930, 8, 61, 931 },
    { "big_skill_walk3_fix_igm", "small_skill_walk3_fix_igm", 932, 933, 9, 62, 934 },
};

const char *GetWeaponNotificationIconById(int id)
{
    for (int i = 0; i != 16; ++i) {
        if (PrimWeaponsDataIGM[i].m_unk_20 == id)
            return PrimWeaponsDataIGM[i].m_unk_8.c_str();
    }
    for (int i = 0; i != 8; ++i) {
        if (SecWeaponsDataIGM[i].m_unk_20 == id)
            return SecWeaponsDataIGM[i].m_unk_8.c_str();
    }
    return "";
}

std::string IntToString(int number)
{
    char text[50];
    sprintf(text, "%d", number);
    return std::string(text);
}

int GetSkillReqFromShopID(int shopId)
{
    for (int i = 0; i != 19; ++i) {
        if (SkillDataIGM[i].m_unk_14 == shopId)
            return SkillDataIGM[i].m_unk_18;
    }
    return -1;
}

SSkillData *GetSkillInfoIGM(int index)
{
    return &SkillDataIGM[index];
}

SWeaponSelectData *GetWeaponSecWeaponInfoIGM(int index)
{
    return &SecWeaponsDataIGM[index];
}

SWeaponSelectData *GetWeaponPrimWeaponInfoIGM(int index)
{
    return &PrimWeaponsDataIGM[index];
}
