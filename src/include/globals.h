#pragma once
// Global variables.
#include "all.h"
extern unsigned char na[19967]; // 0x4700de size 0x4dff, type not known
extern unsigned char Cnk[2048]; // 0x47a080 size 0x800, type not known
extern unsigned char Cnk_len[512]; // 0x47a880 size 0x200, type not known
extern unsigned char Cnk_lost[2048]; // 0x47aa80 size 0x800, type not known
extern unsigned char log2_[32] __asm("_log2"); // 0x47b280 size 0x20, type not known
extern unsigned char log2_lost[192]; // 0x47b2a0 size 0xc0, type not known
extern unsigned char Res_bit[32]; // 0x47b820 size 0x20, type not known
extern unsigned char samplefreqs[128]; // 0x47b8e0 size 0x80, type not known
extern unsigned char Parity[256]; // 0x47b960 size 0x100, type not known
extern unsigned char Di_opt[2208]; // 0x47ba60 size 0x8a0, type not known
extern unsigned char KEY_HOOK[1044]; // 0x47f3a0 size 0x414, type not known
extern unsigned char sentinel_[32]; // 0x47f7e0 size 0x20, type not known
extern unsigned char luaO_nilobject_[32]; // 0x47f800 size 0x20, type not known
extern unsigned char priority[552]; // 0x47f9f8 size 0x228, type not known
extern unsigned char dummynode_[288]; // 0x47fc20 size 0x120, type not known
extern unsigned char empty[16]; // 0x47fef0 size 0x10, type not known
extern unsigned char a2i[128]; // 0x47ff00 size 0x80, type not known
extern unsigned char ddigits[32]; // 0x47ff80 size 0x20, type not known
extern unsigned char hdigits[32]; // 0x47ffa0 size 0x20, type not known
extern unsigned char nibble_mask[192]; // 0x47ffc0 size 0xc0, type not known
extern unsigned char power_tens[64]; // 0x4802c0 size 0x40, type not known
extern unsigned char null_bitmap[92]; // 0x480b24 size 0x5c, type not known
extern unsigned char null_outline[128]; // 0x480b80 size 0x80, type not known
extern unsigned char border[96]; // 0x480c60 size 0x60, type not known
extern unsigned char fixed_td[256]; // 0x480cc0 size 0x100, type not known
extern unsigned char fixed_tl[4096]; // 0x480dc0 size 0x1000, type not known
extern unsigned char cpdext[128]; // 0x481dc0 size 0x80, type not known
extern unsigned char cpdist[128]; // 0x481e40 size 0x80, type not known
extern unsigned char cplext[128]; // 0x481ec0 size 0x80, type not known
extern unsigned char cplens[320]; // 0x481f40 size 0x140, type not known
extern unsigned char Pop_Push_Count[256]; // 0x4820e0 size 0x100, type not known
extern unsigned char opcode_length[256]; // 0x4821e0 size 0x100, type not known
extern unsigned char sbit_metrics_fields[40]; // 0x482600 size 0x28, type not known
extern unsigned char winpe_rsrc_data_entry_fields[24]; // 0x4921e0 size 0x18, type not known
extern unsigned char winpe_rsrc_dir_entry_fields[40]; // 0x4921f8 size 0x28, type not known
extern unsigned char winpe_rsrc_dir_fields[32]; // 0x492220 size 0x20, type not known
extern unsigned char winpe32_section_fields[32]; // 0x492240 size 0x20, type not known
extern unsigned char winpe32_header_fields[52]; // 0x492260 size 0x34, type not known
extern unsigned char winne_header_fields[24]; // 0x492294 size 0x18, type not known
extern unsigned char winmz_header_fields[20]; // 0x4922ac size 0x14, type not known
extern unsigned char winfnt_header_fields[160]; // 0x4922c0 size 0xa0, type not known
extern unsigned char pfr_header_fields[192]; // 0x492360 size 0xc0, type not known
extern unsigned char pcf_table_header[24]; // 0x492420 size 0x18, type not known
extern unsigned char pcf_toc_header[16]; // 0x492438 size 0x10, type not known
extern unsigned char pcf_property_header[20]; // 0x492448 size 0x14, type not known
extern unsigned char pcf_property_msb_header[20]; // 0x49245c size 0x14, type not known
extern unsigned char pcf_compressed_metric_header[48]; // 0x492470 size 0x30, type not known
extern unsigned char pcf_metric_header[32]; // 0x4924a0 size 0x20, type not known
extern unsigned char pcf_metric_msb_header[32]; // 0x4924c0 size 0x20, type not known
extern unsigned char pcf_accel_header[64]; // 0x4924e0 size 0x40, type not known
extern unsigned char pcf_accel_msb_header[72]; // 0x492520 size 0x48, type not known
extern unsigned char onebppswaptable[256]; // 0x492860 size 0x100, type not known
extern unsigned char twobppswaptable[256]; // 0x492960 size 0x100, type not known
extern unsigned char fourbppswaptable[1504]; // 0x492a60 size 0x5e0, type not known
extern unsigned char g_appleUserInfoSent[2]; // 0x5165ca size 0x2, type not known
extern int previousTime; // 0x5165cc size 0x4
extern int g_ScreenW; // 0x5165dc size 0x4, type not known
extern int g_ScreenH; // 0x5165e0 size 0x4, type not known
extern int g_WLanEnabled; // 0x5166f0 size 0x4, type not known
extern int g_WLanLastCheckTime; // 0x5166f4 size 0x4, type not known
extern const char *beginSound; // 0x516740 size 0x4
extern const char *successSound; // 0x516744 size 0x4
extern const char *failureSound; // 0x516748 size 0x4
extern unsigned char kCraneBounds[20]; // 0x51674c size 0x14, type not known
extern unsigned char kCraneCrateBounds[32]; // 0x516760 size 0x20, type not known
extern int kCraneCratesCount; // 0x516780 size 0x4, type not known
extern unsigned char SOUNDS_NOT_TO_SAVE[8]; // 0x5167a0 size 0x8, type not known
extern unsigned char SOUNDS_TO_SAVE[24]; // 0x5167a8 size 0x18, type not known
extern unsigned char SOUNDS_NOT_TO_STOP_ON_SKIP_CINEMATIC[100]; // 0x5167c0 size 0x64, type not known
extern int dbgTriangles0; // 0x516830 size 0x4, type not known
extern int dbgTriangles1; // 0x516834 size 0x4, type not known
extern int dbgTriangles2; // 0x516838 size 0x4, type not known
extern int dbgTriangles3; // 0x51683c size 0x4, type not known
extern unsigned char g_BtnsSequence[64]; // 0x516840 size 0x40, type not known
extern const char *g_buttonsNames[12]; // 0x516880 size 0x30
extern unsigned char FALL_ANIMS[36]; // 0x5168c0 size 0x24, type not known
extern unsigned char FALL_SOUNDS[28]; // 0x5168e4 size 0x1c, type not known
extern unsigned char MOVE_ANIM_NAMES[3968]; // 0x516900 size 0xf80, type not known
extern unsigned char NPC_SHOOT_ANIM_NAMES[156]; // 0x517880 size 0x9c, type not known
extern unsigned char NPC_IDLE_STANDING_ANIM_NAMES[36]; // 0x51791c size 0x24, type not known
extern unsigned char NPC_HURT_ANIM_NAMES[128]; // 0x517940 size 0x80, type not known
extern unsigned char STATE_ANIM_NAMES[4032]; // 0x5179c0 size 0xfc0, type not known
extern unsigned char SHOOT_ANIM_NAMES[352]; // 0x518980 size 0x160, type not known
extern unsigned char HURT_ANIM_NAMES[112]; // 0x518ae0 size 0x70, type not known
extern unsigned char SHOTGUN_RELOAD_ANIM_NAMES[16]; // 0x518b50 size 0x10, type not known
extern unsigned char SPECIAL_JUMPS_ANIMS[168]; // 0x518b60 size 0xa8, type not known
extern const char *kDeathCamNode; // 0x518c1c size 0x4
extern const char *kMeleeCamNode; // 0x518c20 size 0x4
extern bool g_noCameraRoll; // 0x518c34 size 0x1, type not known
extern unsigned char g_bFailedMinigame[3]; // 0x518c5d size 0x3, type not known
extern unsigned char cheatButton1Name[11]; // 0x518e68 size 0xb, type not known
extern unsigned char cheatButton2Name[11]; // 0x518e73 size 0xb, type not known
extern unsigned char cheatButton3Name[11]; // 0x518e7e size 0xb, type not known
extern unsigned char UnlockPistolsDescriptions[160]; // 0x518ea0 size 0xa0, type not known
extern unsigned char UnlockShotgunsDescriptions[64]; // 0x518f40 size 0x40, type not known
extern unsigned char UnlockSmgsDescriptions[160]; // 0x518f80 size 0xa0, type not known
extern unsigned char UnlockAssaultRiflesDescriptions[100]; // 0x519020 size 0x64, type not known
extern int g_GameDelegate; // 0x5190c0 size 0x4, type not known
extern int g_device; // 0x5190c4 size 0x4, type not known
extern C9mmSceneManager *g_sceneManager; // 0x5190c8 size 0x4
extern bool needUpdateFullscreen; // 0x5190cc size 0x1, type not known
extern bool storeFullScreenValue; // 0x5190cd size 0x1, type not known
extern bool storeActive; // 0x5190ce size 0x1, type not known
extern bool storeResolutionValue; // 0x5190cf size 0x1, type not known
extern bool IgpOpen; // 0x5190d0 size 0x1, type not known
extern unsigned char GlLiveOpen[3]; // 0x5190d1 size 0x3, type not known
extern unsigned char requestingMode[12]; // 0x5190d4 size 0xc, type not known
extern unsigned char realFullScreenResolutions[40]; // 0x5190e0 size 0x28, type not known
extern unsigned char is9mmFullscreen[2]; // 0x519108 size 0x2, type not known
extern bool mustApplyChangeScreenParameters; // 0x519110 size 0x1, type not known
extern unsigned char hidedOtherApplications[15]; // 0x519111 size 0xf, type not known
extern int timeIdleUser; // 0x519120 size 0x4, type not known
extern unsigned char timeSleep[5]; // 0x519124 size 0x5, type not known
extern bool g_endAndCloseApp; // 0x519129 size 0x1, type not known
extern unsigned char needToggleFullscreen[2]; // 0x51912a size 0x2, type not known
extern unsigned char m_MACScaleFactor[8]; // 0x51912c size 0x8, type not known
extern int m_scaleFactor; // 0x519134 size 0x4, type not known
extern int g_dPad; // 0x519138 size 0x4, type not known
extern int g_dPadLast; // 0x51913c size 0x4, type not known
extern unsigned char g_dPadStates[36]; // 0x519140 size 0x24, type not known
extern unsigned char g_dPadIds[16]; // 0x519164 size 0x10, type not known
extern bool mDownProcessed; // 0x519174 size 0x1, type not known
extern unsigned char mUpProcessed[3]; // 0x519175 size 0x3, type not known
extern int timeLastJoystickUpdate; // 0x519178 size 0x4, type not known
extern unsigned char iHighGraphicsDevice[20]; // 0x51917c size 0x14, type not known
extern bool b_init_was_made; // 0x519190 size 0x1, type not known
extern unsigned char b_must_recreate_mm_buttons_when_quit[3]; // 0x519191 size 0x3, type not known
extern int IGP_VERSION; // 0x519194 size 0x4, type not known
extern unsigned char LANG_LIST[24]; // 0x519198 size 0x18, type not known
extern int g_sendDelegate; // 0x5191b0 size 0x4, type not known
extern bool b_gllive_init_was_made; // 0x5191b4 size 0x1, type not known
extern unsigned char b_gllive_must_recreate_mm_buttons_when_quit[35]; // 0x5191b5 size 0x23, type not known
extern unsigned char base64EncodeTable[36]; // 0x519200 size 0x24, type not known
extern unsigned char l_file_list[32]; // 0x51a6c0 size 0x20, type not known
extern int kLinkLocalAddressKey; // 0x51e980 size 0x4, type not known
extern unsigned char kDefaultRouteKey[28]; // 0x51e984 size 0x1c, type not known
extern unsigned char versionNames[64]; // 0x52b8e0 size 0x40, type not known
extern unsigned char co_funcs[56]; // 0x52c4c0 size 0x38, type not known
extern unsigned char statnames[40]; // 0x52c4f8 size 0x28, type not known
extern unsigned char base_funcs[224]; // 0x52c520 size 0xe0, type not known
extern unsigned char dblib[120]; // 0x52c620 size 0x78, type not known
extern unsigned char lualibs[96]; // 0x52c6c0 size 0x60, type not known
extern unsigned char iolib[96]; // 0x52c720 size 0x60, type not known
extern unsigned char flib[80]; // 0x52c780 size 0x50, type not known
extern unsigned char mathlib[232]; // 0x52c880 size 0xe8, type not known
extern unsigned char pk_funcs[24]; // 0x52c968 size 0x18, type not known
extern unsigned char loaders[20]; // 0x52c980 size 0x14, type not known
extern unsigned char ll_funcs[44]; // 0x52c994 size 0x2c, type not known
extern unsigned char syslib[96]; // 0x52c9c0 size 0x60, type not known
extern unsigned char strlib[128]; // 0x52ca40 size 0x80, type not known
extern unsigned char tab_funcs[96]; // 0x52cac0 size 0x60, type not known
extern unsigned char autofit_module_class[36]; // 0x52cbc0 size 0x24, type not known
extern unsigned char bdf_driver_class[128]; // 0x52ccc0 size 0x80, type not known
extern unsigned char bdf_cmap_class[64]; // 0x52cd40 size 0x40, type not known
extern unsigned char bdf_services[24]; // 0x52d2b0 size 0x18, type not known
extern unsigned char bdf_service_bdf[24]; // 0x52d2c8 size 0x18, type not known
extern unsigned char t42_driver_class[128]; // 0x52e3a0 size 0x80, type not known
extern unsigned char t42_keywords[704]; // 0x52e420 size 0x2c0, type not known
extern unsigned char t42_services[40]; // 0x52e6e0 size 0x28, type not known
extern unsigned char t42_service_ps_info[12]; // 0x52e708 size 0xc, type not known
extern int t42_service_ps_font_name; // 0x52e714 size 0x4, type not known
extern unsigned char t42_service_glyph_dict[8]; // 0x52e718 size 0x8, type not known
extern unsigned char cid_field_records[1792]; // 0x52e7a0 size 0x700, type not known
extern unsigned char cid_services[40]; // 0x52eea0 size 0x28, type not known
extern int cid_service_cid_info; // 0x52eec8 size 0x4, type not known
extern unsigned char cid_service_ps_info[12]; // 0x52eecc size 0xc, type not known
extern unsigned char cid_service_ps_name[8]; // 0x52eed8 size 0x8, type not known
extern unsigned char sfnt_module_class[64]; // 0x52eee0 size 0x40, type not known
extern unsigned char sfnt_interface[160]; // 0x52ef20 size 0xa0, type not known
extern unsigned char sfnt_services[48]; // 0x52f200 size 0x30, type not known
extern unsigned char sfnt_service_bdf[8]; // 0x52f234 size 0x8, type not known
extern unsigned char sfnt_service_glyph_dict[8]; // 0x52f23c size 0x8, type not known
extern int sfnt_service_ps_name; // 0x52f244 size 0x4, type not known
extern unsigned char sfnt_service_sfnt_table[24]; // 0x52f248 size 0x18, type not known
extern unsigned char afm_parser_funcs[12]; // 0x52f450 size 0xc, type not known
extern unsigned char afm_key_table[320]; // 0x52f500 size 0x140, type not known
extern unsigned char winfnt_driver_class[128]; // 0x52f700 size 0x80, type not known
extern unsigned char fnt_cmap_class_rec[40]; // 0x52f780 size 0x28, type not known
extern unsigned char winfnt_services[24]; // 0x52f7a8 size 0x18, type not known
extern unsigned char winfnt_service_rec[32]; // 0x52f7c0 size 0x20, type not known
extern unsigned char pfr_driver_class[104]; // 0x52f7e0 size 0x68, type not known
extern unsigned char pfr_metrics_service_rec[24]; // 0x52f848 size 0x18, type not known
extern unsigned char pfr_cmap_class_rec[64]; // 0x52f860 size 0x40, type not known
extern unsigned char pfr_phy_font_extra_items[40]; // 0x52f8a0 size 0x28, type not known
extern unsigned char pfr_services[24]; // 0x52f8c8 size 0x18, type not known
extern unsigned char pcf_driver_class[128]; // 0x52f8e0 size 0x80, type not known
extern unsigned char pcf_cmap_class[40]; // 0x52f960 size 0x28, type not known
extern unsigned char pcf_services[24]; // 0x52f988 size 0x18, type not known
extern unsigned char pcf_service_bdf[32]; // 0x52f9a0 size 0x20, type not known
extern unsigned char sStandardUsageTables[16]; // 0x55b138 size 0x10, type not known
extern unsigned char igp_html_webView[12]; // 0x55b194 size 0xc, type not known
extern unsigned char crc_table_computed[32]; // 0x55baa0 size 0x20, type not known
extern unsigned char crc_table[1024]; // 0x55bac0 size 0x400, type not known
extern int s_strDebugs; // 0x58db90 size 0x4, type not known
extern int s_strDebugs2; // 0x58db94 size 0x4, type not known
extern unsigned int g_nRandomSeed; // 0x58dbc0 size 0x4
extern int s_config; // 0x58dbc4 size 0x4, type not known
extern int g_CustomGlitchFactory; // 0x58dbc8 size 0x4, type not known
extern CCustomFileSystem *g_FileSystem; // 0x58dbcc size 0x4
extern CCustomColladaFactory g_customColladaFactory; // 0x58dbd0 size 0x4, type not known
extern unsigned char k_linePoints[32]; // 0x58dbe0 size 0x20, type not known
extern int g_customResFactory; // 0x58dc00 size 0x4, type not known
extern unsigned char PrimWeaponsDataIGM[640]; // 0x597840 size 0x280, type not known
extern unsigned char SecWeaponsDataIGM[320]; // 0x597ac0 size 0x140, type not known
extern unsigned char SkillDataIGM[544]; // 0x597c00 size 0x220, type not known
extern const char *SOUNDS[33]; // 0x597e20 size 0x84
extern const char *SOUNDS_TO_TURN_OFF[7]; // 0x597ea4 size 0x1c
extern unsigned char AmmoItemsDataIGM[64]; // 0x597ec0 size 0x40, type not known
extern unsigned char ExplosiveAmmoItemsDataIGM[64]; // 0x597f00 size 0x40, type not known
extern unsigned char ProtectionItemsDataIGM[64]; // 0x597f40 size 0x40, type not known
extern unsigned char SpecialItemsDataIGM[32]; // 0x597f80 size 0x20, type not known
extern unsigned char ExtendedMagItemsDataIGM[96]; // 0x597fa0 size 0x60, type not known
extern unsigned char CoinItemsDataIGM[64]; // 0x598000 size 0x40, type not known
extern unsigned char UnlockPistolsDataIGM[128]; // 0x598040 size 0x80, type not known
extern unsigned char UnlockShotgunsDataIGM[64]; // 0x5980c0 size 0x40, type not known
extern unsigned char UnlockSmgsDataIGM[128]; // 0x598100 size 0x80, type not known
extern unsigned char UnlockAssaultRiflesDataIGM[96]; // 0x598180 size 0x60, type not known
extern unsigned char UnlockSkillsDataIGM[256]; // 0x5981e0 size 0x100, type not known
extern int requestingDisplay; // 0x598300 size 0x4, type not known
extern int FullScreenHValue; // 0x598304 size 0x4, type not known
extern unsigned char FullScreenWValue[16]; // 0x598308 size 0x10, type not known
extern unsigned char m_NetworkInterfaceName[8]; // 0x598318 size 0x8, type not known
extern unsigned char g_moudlePath[512]; // 0x598320 size 0x200, type not known
extern unsigned char g_bInterruptReceived_Pause[32]; // 0x598520 size 0x20, type not known
extern unsigned char GLLIVE_TXT_LANGUAGE_LIST[64]; // 0x598540 size 0x40, type not known
extern unsigned char GLLIVE_TXT_UPDATE_DESIGN[64]; // 0x598580 size 0x40, type not known
extern unsigned char GLLIVE_TXT_NET_ERROR[64]; // 0x5985c0 size 0x40, type not known
extern unsigned char GLLIVE_TXT_OK[64]; // 0x598600 size 0x40, type not known
extern unsigned char GLLIVE_TXT_LOADING[40]; // 0x598640 size 0x28, type not known
extern unsigned char Stats[8]; // 0x598668 size 0x8, type not known
extern unsigned char TXT_LANGUAGE_LIST[64]; // 0x599120 size 0x40, type not known
extern unsigned char TXT_LOADING[64]; // 0x599160 size 0x40, type not known
extern unsigned char TXT_NET_ERROR[64]; // 0x5991a0 size 0x40, type not known
extern unsigned char TXT_OK[64]; // 0x5991e0 size 0x40, type not known
extern unsigned char TXT_UPDATE_DESIGN[64]; // 0x599220 size 0x40, type not known
extern unsigned char SENDINFO_GAME_CODE[256]; // 0x599260 size 0x100, type not known
namespace Menus {
extern unsigned char szIGSubtitleCharName[38919]; // 0x44c511 size 0x9807, type not known
extern int g_axisDetected; // 0x5168b0 size 0x4, type not known
extern unsigned char g_axisMove[12]; // 0x5168b4 size 0xc, type not known
extern unsigned char resChangetimer[8]; // 0x58dbd8 size 0x8, type not known
}
namespace {
extern unsigned char PLAYER_LEVEL_REQUIREMENT[304]; // 0x475280 size 0x130, type not known
extern unsigned char itemDescriptions[276]; // 0x475e60 size 0x114, type not known
extern unsigned char PLAYER_NAME_COLORS[2136]; // 0x475f88 size 0x858, type not known
extern unsigned char notification_id[40]; // 0x4778c8 size 0x28, type not known
extern unsigned char BTN_GAMET_VAL[12]; // 0x477cb0 size 0xc, type not known
extern int BTN_LVL_VAL[5] __asm("__ZN12_GLOBAL__N_1L11BTN_LVL_VALE"); // 0x477cbc size 0x14
extern unsigned char BTN_TIME_LIMIT_VAL[20]; // 0x477cd0 size 0x14, type not known
extern unsigned char BTN_SCORE_LIMIT_VAL[28]; // 0x477ce4 size 0x1c, type not known
extern unsigned char BTN_PLAYERL_VAL[44]; // 0x477d00 size 0x2c, type not known
extern unsigned char BTN_AIM_ASSIST_VAL[12]; // 0x477d2c size 0xc, type not known
extern unsigned char BTN_FRIENDS_ONLY_VAL[296]; // 0x477d38 size 0x128, type not known
extern unsigned char LEVEL_REQUIREMENTS_ONLINE[192]; // 0x477e60 size 0xc0, type not known
extern unsigned char LEVEL_UP_ITEMS_ONLINE[288]; // 0x477f20 size 0x120, type not known
extern unsigned char LEVEL_UP_AMOUNTS_ONLINE[288]; // 0x478040 size 0x120, type not known
extern unsigned char LEVEL_REQUIREMENTS_LOCAL[180]; // 0x478160 size 0xb4, type not known
extern unsigned char ITEM_NAME_IDS[276]; // 0x478540 size 0x114, type not known
extern unsigned char MPMAP_NAME[16]; // 0x478654 size 0x10, type not known
extern unsigned char MPMODE_NAME[28]; // 0x478664 size 0x1c, type not known
extern unsigned char ACHIEVEMENT_IDS[352]; // 0x478680 size 0x160, type not known
extern unsigned char LevelInfoSP[256]; // 0x518c80 size 0x100, type not known
extern unsigned char LevelInfoMP[96]; // 0x518d80 size 0x60, type not known
extern unsigned char LevelIGMInfoMP[80]; // 0x518de0 size 0x50, type not known
extern unsigned char MONEY_PACK_PRICES[40]; // 0x518e40 size 0x28, type not known
extern unsigned char MP_MUSIC[160]; // 0x51e8a0 size 0xa0, type not known
extern const char *SUBTITLES_ASIAN_FIELD[6]; // 0x520508 size 0x18
extern const char *bullet_time_begin; // 0x52098c size 0x4
extern const char *bullet_time_end[4]; // 0x520990 size 0x10
extern unsigned char pickable_anim[12]; // 0x520da0 size 0xc, type not known
extern unsigned char pickable_text[20]; // 0x520dac size 0x14, type not known
extern unsigned char pickable_item[96]; // 0x520dc0 size 0x60, type not known
extern const char *HintButtons[16]; // 0x520e20 size 0x40
extern unsigned char hurt_direction[64]; // 0x522120 size 0x40, type not known
extern unsigned char MP_DEATH_ANIMS[64]; // 0x5222a0 size 0x40, type not known
extern unsigned char g_anims[64]; // 0x5286a0 size 0x40, type not known
extern const char *MP_PROFILE_FILE_NAME; // 0x52905c size 0x4
extern unsigned char achievementsData[480]; // 0x52a760 size 0x1e0, type not known
extern unsigned char achievementAnchors[48]; // 0x52a940 size 0x30, type not known
extern const char *COUNTER_UP_SOUND; // 0x52a970 size 0x4
extern const char *STAT_CONFIRM_SOUND[3]; // 0x52a974 size 0xc
extern char *POST_URL; // 0x52aac0 size 0x4
extern const char *TRACKING_LOG_FILE[7]; // 0x52aac4 size 0x1c
extern unsigned char PRODUCT_ID[40]; // 0x52afc0 size 0x28, type not known
extern int TRANSACTION_POST_REQUEST; // 0x52afe8 size 0x4, type not known
extern unsigned char BASE_POST_REQUEST[20]; // 0x52afec size 0x14, type not known
extern unsigned char LEVEL_UP_AWARDS_ONLINE[1152]; // 0x55a360 size 0x480, type not known
extern unsigned char LEVEL_UP_AWARDS_LOCAL[1152]; // 0x55a7e0 size 0x480, type not known
extern unsigned char ITEM_COST[276]; // 0x55ac80 size 0x114, type not known
extern int percentStr; // 0x55aea8 size 0x4, type not known
extern int dict; // 0x55b60c size 0x4, type not known
extern unsigned char Stats[8]; // 0x55c528 size 0x8, type not known
}
namespace gameswf {
extern unsigned char s_stepsize[356]; // 0x496bc0 size 0x164, type not known
extern unsigned char s_sample_rate_table[508]; // 0x496d24 size 0x1fc, type not known
extern unsigned char s_function_names[136]; // 0x51d300 size 0x88, type not known
extern unsigned char sqrt_table[256]; // 0x51d4c0 size 0x100, type not known
extern unsigned char s_verbose_parse[2]; // 0x51d615 size 0x2, type not known
extern bool s_use_cached_movie_instance; // 0x51d617 size 0x1, type not known
extern glitch::video::ITexture *(*s_texture_loader_callback)(const char *, int &, int &); // 0x51d618 size 0x4
extern void (*s_log_callback)(bool, const char *); // 0x51d61c size 0x4
extern int s_use_cached_movie_def; // 0x51d620 size 0x4, type not known
extern unsigned char s_curve_max_pixel_error[28]; // 0x51d624 size 0x1c, type not known
extern unsigned char s_index_update_table_2bits[8]; // 0x51d640 size 0x8, type not known
extern unsigned char s_index_update_table_3bits[24]; // 0x51d648 size 0x18, type not known
extern unsigned char s_index_update_table_4bits[32]; // 0x51d660 size 0x20, type not known
extern unsigned char s_index_update_table_5bits[64]; // 0x51d680 size 0x40, type not known
extern const char *FN_NAMES[8]; // 0x557740 size 0x20
extern unsigned char s_color_transform_member_map[12]; // 0x55d3f4 size 0xc, type not known
extern unsigned char as_global_textformat_ctor_paramnames[264]; // 0x55d400 size 0x108, type not known
extern unsigned char s_fnames_string[16]; // 0x55d508 size 0x10, type not known
extern unsigned char s_instr[12]; // 0x55d554 size 0xc, type not known
extern unsigned char s_empty_name[20]; // 0x55d56c size 0x14, type not known
extern unsigned char s_buffer[500]; // 0x55d640 size 0x1f4, type not known
extern unsigned char s_tag_loaders[12]; // 0x55d834 size 0xc, type not known
extern int s_static_strings; // 0x55d840 size 0x4, type not known
extern int s_standard_property_map; // 0x55d844 size 0x4, type not known
extern unsigned char s_gameswf_version[20]; // 0x55d848 size 0x14, type not known
extern int s_shared_libs; // 0x55d85c size 0x4, type not known
extern unsigned char s_property_names[440]; // 0x55d860 size 0x1b8, type not known
extern gameswf::tu_file *(*s_opener_function)(const char *); // 0x55da18 size 0x4
extern int s_use_cache_files; // 0x55da1c size 0x4, type not known
extern void (*s_fscommand_handler[8])(gameswf::character *, const char *, const char *); // 0x55da20 size 0x20
extern gameswf::hash<gameswf::tu_stringi, gameswf::as_value, gameswf::stringi_hash_functor<gameswf::tu_stringi> > *s_standard_method_map[8]; // 0x55da40 size 0x20
extern int s_gameswf_engine; // 0x55da6c size 0x4, type not known
extern unsigned char s_sound_handler[8]; // 0x55da70 size 0x8, type not known
extern unsigned char s_tesselator_accepter_allocator[196612]; // 0x55dae0 size 0x30004, type not known
extern gameswf::render_handler *s_render_handler; // 0x599094
}
namespace gameswf { namespace tesselate {
extern unsigned char s_tolerance[28]; // 0x51d6c4 size 0x1c, type not known
extern unsigned char s_current_path[16]; // 0x55dab0 size 0x10, type not known
extern unsigned char s_current_segments[32]; // 0x55dac0 size 0x20, type not known
extern int s_current_line_style; // 0x58daf0 size 0x4
extern gameswf::tesselate::trapezoid_accepter *s_accepter; // 0x58daf4 size 0x4
extern float s_last_point[2]; // 0x58daf8 size 0x8
extern int s_current_right_style; // 0x58db00 size 0x4
extern int s_current_left_style; // 0x58db04 size 0x4
extern bool s_shape_has_fill; // 0x58db08 size 0x1, type not known
extern unsigned char s_shape_has_line[3]; // 0x58db09 size 0x3, type not known
}}
namespace gameswf { namespace tesselate_new {
extern int s_tolerance; // 0x51d6c0 size 0x4, type not known
extern unsigned char s_path_parts[16]; // 0x55daa0 size 0x10, type not known
extern gameswf::tesselate_new::mesh_accepter *s_accepter; // 0x58dae4 size 0x4
extern float s_last_point[2]; // 0x58dae8 size 0x8
}}
namespace gameswf { namespace tu_random {
extern unsigned char s_generator[40]; // 0x58db40 size 0x28, type not known
}}
namespace glitch {
extern int InitializationCount; // 0x51ce7c size 0x4, type not known
extern std::map<unsigned int, glitch::video::IBatchBaker *, std::less<unsigned int>, glitch::core::SAllocator<std::pair<const unsigned int, glitch::video::IBatchBaker *> > > BakerMap; // 0x598c78 size 0x28
}
namespace glitch { namespace collada { namespace {
extern unsigned char ShaderParameterValueTypeMap[96]; // 0x493040 size 0x60, type not known
}}}
namespace glitch { namespace core {
extern unsigned char fast_atof_table[1312]; // 0x4940a0 size 0x520, type not known
extern unsigned char IdentityMatrix[96]; // 0x598740 size 0x60, type not known
}}
namespace glitch { namespace core { namespace {
extern void *ProcessBufferHeap[5]; // 0x55c18c size 0x14
extern int processBufferHeapInitDummy; // 0x55c1a0 size 0x4
}}}
namespace glitch { namespace core { namespace detail { namespace {
extern glitch::core::stringw *SharedStringHeap; // 0x55c16c size 0x4
extern int initSharedStringHeapDummy; // 0x55c170 size 0x4, type not known
}}}}
namespace glitch { namespace gui {
extern unsigned char BuiltInFontData[8268]; // 0x51ab20 size 0x204c, type not known
extern int BuiltInFontDataSize; // 0x51cb6c size 0x4, type not known
extern int GLITCH_XML_FORMAT_GUI_ENV; // 0x51cb70 size 0x4, type not known
extern int GLITCH_XML_FORMAT_GUI_ELEMENT; // 0x51cb74 size 0x4, type not known
extern const wchar_t *GLITCH_XML_FORMAT_GUI_ELEMENT_ATTR_TYPE; // 0x51cb78 size 0x4
extern const wchar_t *Template[56]; // 0x53afc0 size 0xe0
extern unsigned char GUIElementTypeNames[92]; // 0x53c8e0 size 0x5c, type not known
extern unsigned char GUISkinTypeNames[36]; // 0x53c93c size 0x24, type not known
extern const char *GUISkinColorNames[24]; // 0x53fd60 size 0x60
extern const char *GUISkinSizeNames[16]; // 0x53fdc0 size 0x40
extern const char *GUISkinTextNames[16]; // 0x53fe00 size 0x40
extern const char *GUISkinIconNames[24]; // 0x53fe40 size 0x60
extern unsigned char GUIAlignmentNames[28]; // 0x541364 size 0x1c, type not known
extern unsigned char GUIColumnOrderingNames[24]; // 0x541c7c size 0x18, type not known
extern unsigned char GUIOrderingModeNames[12]; // 0x541c94 size 0xc, type not known
}}
namespace glitch { namespace io {
extern wchar_t XMLWSChar[10]; // 0x545960 size 0x28
}}
namespace glitch { namespace memory {
extern unsigned char Matrix4Pool[24]; // 0x599038 size 0x18, type not known
extern unsigned char Aabbox3dfPool[24]; // 0x599050 size 0x18, type not known
}}
namespace glitch { namespace ps {
}}
namespace glitch { namespace scene {
extern unsigned char SceneNodeAnimatorTypeNames[64]; // 0x547500 size 0x40, type not known
extern unsigned char ParticleEmitterTypeNames[32]; // 0x54bea0 size 0x20, type not known
extern unsigned char ParticleAffectorTypeNames[32]; // 0x54bec0 size 0x20, type not known
extern unsigned char AutomaticCullingNames[28]; // 0x54f404 size 0x1c, type not known
}}
namespace glitch { namespace scene { namespace {
extern unsigned char ColladaPrimitiveMap[32]; // 0x495a40 size 0x20, type not known
}}}
namespace glitch { namespace video { namespace {
extern unsigned char BlendEquationMap[28]; // 0x495544 size 0x1c, type not known
extern unsigned char BlendFactorMap[60]; // 0x495560 size 0x3c, type not known
extern unsigned char FaceCullingMap[36]; // 0x49559c size 0x24, type not known
extern unsigned char CompareFuncMap[32]; // 0x4955c0 size 0x20, type not known
extern unsigned char StencilOpMap[32]; // 0x4955e0 size 0x20, type not known
extern unsigned char FaceWindingMap[8]; // 0x495600 size 0x8, type not known
extern unsigned char PolygonModeMap[12]; // 0x495608 size 0xc, type not known
extern unsigned char TextureTypeMap[16]; // 0x495614 size 0x10, type not known
extern unsigned char TextureFilterMap[24]; // 0x495624 size 0x18, type not known
extern unsigned char TextureWrapModeMap[20]; // 0x49563c size 0x14, type not known
extern unsigned char BufferUsageMap[20]; // 0x495650 size 0x14, type not known
extern unsigned char BufferTypeMap[20]; // 0x495664 size 0x14, type not known
extern unsigned char IndexTypeMap[40]; // 0x495678 size 0x28, type not known
extern unsigned char PrimitiveTypeMap[36]; // 0x4956a0 size 0x24, type not known
extern unsigned char BufferAccessMap[24]; // 0x4956c4 size 0x18, type not known
extern unsigned char VertexAttributeTypeMap[36]; // 0x4956dc size 0x24, type not known
extern unsigned char DefaultAttributeValue[512]; // 0x495700 size 0x200, type not known
extern unsigned char PlaceHolderBasename[32]; // 0x5505a0 size 0x20, type not known
extern int NullLightPtr; // 0x55c6c8 size 0x4, type not known
extern unsigned char PlaceHolderColor[11]; // 0x55c6fd size 0xb, type not known
extern int registation; // 0x55c760 size 0x4
}}}
namespace vox {
extern unsigned char adaptive[64]; // 0x47c340 size 0x40, type not known
}
