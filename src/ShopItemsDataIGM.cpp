// The texts, prices and order of everything that the shop of the in-game menu sells
#include "glitch/ps/PSConstants.h"
#include <string>

struct ShopItemInfo {
    std::string m_name;
    int m_titleId;
    int m_descriptionId; // -1: the text is put together from weapon and damage
    int m_itemId;
};

struct CoinItemInfo {
    std::string m_name;
    int m_cashPackageId;
};

struct UnlockDescription {
    int m_unk_0;
    int m_damageId;
    int m_weaponId;
    int m_unk_C;
    bool m_dual;
};

ShopItemInfo AmmoItemsDataIGM[4] = {
    { "aitem1", 836, 867, 6 },
    { "aitem3", 838, 869, 8 },
    { "aitem5", 840, 871, 10 },
    { "aitem7", 842, 873, 12 },
};

ShopItemInfo ExplosiveAmmoItemsDataIGM[4] = {
    { "eaitem1", 844, 875, 16 },
    { "eaitem3", 846, 877, 18 },
    { "eaitem5", 848, 879, 20 },
    { "eaitem7", 850, 881, 22 },
};

ShopItemInfo ProtectionItemsDataIGM[3] = {
    { "pitem1", 861, 892, 0 },
    { "pitem3", 863, 894, 2 },
    { "pitem5", 865, 896, 4 },
};

ShopItemInfo SpecialItemsDataIGM[2] = {
    { "sitem1", 858, 889, 30 },
    { "sitem2", 859, 890, 14 },
};

ShopItemInfo ExtendedMagItemsDataIGM[6] = {
    { "exitem4", 852, 883, 24 },
    { "exitem5", 853, 884, 25 },
    { "exitem6", 854, 885, 26 },
    { "exitem7", 855, 886, 27 },
    { "exitem8", 857, 888, 29 },
    { "exitem9", 856, 887, 28 },
};

CoinItemInfo CoinItemsDataIGM[5] = {
    { "gtcitem1", 0 },
    { "gtcitem2", 1 },
    { "gtcitem3", 2 },
    { "gtcitem4", 3 },
    { "gtcitem5", 4 },
};

ShopItemInfo UnlockPistolsDataIGM[8] = {
    { "uitem1", 627, -1, 31 },
    { "uitem2", 913, -1, 33 },
    { "uitem3", 628, -1, 46 },
    { "uitem4", 914, -1, 35 },
    { "uitem5", 629, -1, 51 },
    { "uitem6", 915, -1, 37 },
    { "uitem7", 630, -1, 42 },
    { "uitem8", 916, -1, 34 },
};

ShopItemInfo UnlockShotgunsDataIGM[3] = {
    { "uitem9", 633, -1, 50 },
    { "uitem10", 635, -1, 44 },
    { "uitem11", 636, -1, 53 },
};

ShopItemInfo UnlockSmgsDataIGM[7] = {
    { "uitem12", 637, -1, 47 },
    { "uitem13", 917, -1, 36 },
    { "uitem14", 638, -1, 52 },
    { "uitem15", 918, -1, 38 },
    { "uitem16", 645, -1, 43 },
    { "uitem17", 639, -1, 48 },
    { "uitem18", 640, -1, 49 },
};

ShopItemInfo UnlockAssaultRiflesDataIGM[5] = {
    { "uitem19", 641, -1, 32 },
    { "uitem20", 642, -1, 40 },
    { "uitem21", 643, -1, 45 },
    { "uitem22", 644, -1, 41 },
    { "uitem23", 648, -1, 39 },
};

ShopItemInfo UnlockSkillsDataIGM[15] = {
    { "uitem24", 919, 920, 63 },
    { "uitem25", 921, 922, 64 },
    { "uitem26", 924, 925, 65 },
    { "uitem27", 927, 928, 60 },
    { "uitem28", 929, 930, 61 },
    { "uitem29", 932, 933, 62 },
    { "uitem30", 935, 936, 66 },
    { "uitem31", 937, 938, 67 },
    { "uitem32", 940, 941, 68 },
    { "uitem33", 943, 944, 54 },
    { "uitem34", 945, 946, 55 },
    { "uitem35", 948, 949, 56 },
    { "uitem36", 951, 952, 57 },
    { "uitem37", 953, 954, 58 },
    { "uitem38", 956, 957, 59 },
};

UnlockDescription UnlockPistolsDescriptions[8] = {
    { 649, 652, 650, 651, false },
    { 649, 652, 650, 651, true },
    { 653, 656, 654, 655, false },
    { 653, 656, 654, 655, true },
    { 657, 660, 658, 659, false },
    { 657, 660, 658, 659, true },
    { 661, 664, 662, 663, false },
    { 661, 664, 662, 663, true },
};

UnlockDescription UnlockShotgunsDescriptions[3] = {
    { 665, 668, 666, 667, false },
    { 673, 676, 674, 675, false },
    { 677, 680, 678, 679, false },
};

UnlockDescription UnlockSmgsDescriptions[8] = {
    { 681, 684, 682, 683, false },
    { 681, 684, 682, 683, true },
    { 685, 688, 686, 687, false },
    { 685, 688, 686, 687, true },
    { 713, 716, 714, 715, false },
    { 689, 692, 690, 691, false },
    { 693, 696, 694, 695, false },
    { 0, 0, 0, 0, false },
};

UnlockDescription UnlockAssaultRiflesDescriptions[5] = {
    { 697, 700, 698, 699, false },
    { 701, 704, 702, 703, false },
    { 705, 708, 706, 707, false },
    { 709, 712, 710, 711, false },
    { 725, 728, 726, 727, false },
};

ShopItemInfo *GetUnlockSkillsInfoIGM(int index)
{
    return &UnlockSkillsDataIGM[index];
}

UnlockDescription *GetUnlockAssaultRiflesDescriptionsIGM(int index)
{
    return &UnlockAssaultRiflesDescriptions[index];
}

ShopItemInfo *GetUnlockAssaultRiflesInfoIGM(int index)
{
    return &UnlockAssaultRiflesDataIGM[index];
}

UnlockDescription *GetUnlockSmgsDescriptionsIGM(int index)
{
    return &UnlockSmgsDescriptions[index];
}

ShopItemInfo *GetUnlockSmgsInfoIGM(int index)
{
    return &UnlockSmgsDataIGM[index];
}

UnlockDescription *GetUnlockShotgunsDescriptionsIGM(int index)
{
    return &UnlockShotgunsDescriptions[index];
}

ShopItemInfo *GetUnlockShotgunsInfoIGM(int index)
{
    return &UnlockShotgunsDataIGM[index];
}

UnlockDescription *GetUnlockPistolsDescriptionsIGM(int index)
{
    return &UnlockPistolsDescriptions[index];
}

ShopItemInfo *GetUnlockPistolsInfoIGM(int index)
{
    return &UnlockPistolsDataIGM[index];
}

CoinItemInfo *GetCoinItemInfoIGM(int index)
{
    return &CoinItemsDataIGM[index];
}

ShopItemInfo *GetExtendedMagItemInfoIGM(int index)
{
    return &ExtendedMagItemsDataIGM[index];
}

ShopItemInfo *GetSpecialItemInfoIGM(int index)
{
    return &SpecialItemsDataIGM[index];
}

ShopItemInfo *GetProtectionItemInfoIGM(int index)
{
    return &ProtectionItemsDataIGM[index];
}

ShopItemInfo *GetExplosiveAmmoItemInfoIGM(int index)
{
    return &ExplosiveAmmoItemsDataIGM[index];
}

ShopItemInfo *GetAmmoItemInfoIGM(int index)
{
    return &AmmoItemsDataIGM[index];
}
