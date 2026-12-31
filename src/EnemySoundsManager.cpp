#include "game/EnemySoundsManager.h"
#include "functions.h"
#include "globals.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"
#include <stdio.h>

int getRand(int, int);
extern int getRand(int min, int max);
static VoxSoundManager *GetSoundManager()
{
    if (VoxSoundManager::Singleton == NULL) {
        std::printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    return VoxSoundManager::Singleton;
}

EnemySoundsManager::EnemySoundGroup::EnemySoundGroup()
{
}

EnemySoundsManager::EnemySoundGroup::~EnemySoundGroup()
{
}

EnemySoundsManager *EnemySoundsManager::m_instance = 0;

EnemySoundsManager *EnemySoundsManager::GetInstance()
{
    if (!m_instance)
        m_instance = new EnemySoundsManager();

    return m_instance;
}

EnemySoundsManager::EnemySoundsManager()
    : m_unk_720(5000),
      m_unk_724(0),
      m_unk_728(1500),
      m_unk_72C(0),
      m_unk_730(-1),
      m_unk_734(-1),
      m_unk_738(-1),
      m_unk_73C(-1),
      m_unk_740(0.0f, 0.0f, 0.0f),
      m_unk_74C(-1),
      m_unk_750(-1),
      m_unk_754(-1),
      m_unk_758(0),
      m_unk_75C(-1)
{
    InitSounds();
}

void EnemySoundsManager::InitSounds()
{
    m_unk_0[0].m_unk_0.push_back("vfx_misc_latino_gangster_01_161");
    m_unk_0[0].m_unk_0.push_back("vfx_misc_latino_gangster_01_162");
    m_unk_0[0].m_unk_0.push_back("vfx_misc_latino_gangster_01_163");
    m_unk_0[0].m_unk_0.push_back("vfx_misc_latino_gangster_01_164");

    m_unk_0[0].m_unk_C.push_back("vfx_misc_latino_gangster_01_165");
    m_unk_0[0].m_unk_C.push_back("vfx_misc_latino_gangster_01_166");
    m_unk_0[0].m_unk_C.push_back("vfx_misc_latino_gangster_01_167");

    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_3");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_6");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_9");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_12");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_15");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_18");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_21");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_24");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_27");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_30");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_33");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_36");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_37");
    m_unk_0[0].m_unk_18.push_back("vfx_misc_latinogangster1_38");

    m_unk_0[0].m_unk_24.push_back("vfx_misc_latinogangster1_18");
    m_unk_0[0].m_unk_24.push_back("vfx_misc_latinogangster1_21");
    m_unk_0[0].m_unk_24.push_back("vfx_misc_latinogangster1_30");

    m_unk_0[0].m_unk_3C.push_back("vfx_misc_latinogangster1_6");
    m_unk_0[0].m_unk_3C.push_back("vfx_misc_latinogangster1_9");
    m_unk_0[0].m_unk_3C.push_back("vfx_misc_latinogangster1_24");

    m_unk_0[1].m_unk_0.push_back("vfx_misc_latino_gangster_02_169");
    m_unk_0[1].m_unk_0.push_back("vfx_misc_latino_gangster_02_170");
    m_unk_0[1].m_unk_0.push_back("vfx_misc_latino_gangster_02_171");
    m_unk_0[1].m_unk_0.push_back("vfx_misc_latino_gangster_02_172");

    m_unk_0[1].m_unk_C.push_back("vfx_misc_latino_gangster_02_173");
    m_unk_0[1].m_unk_C.push_back("vfx_misc_latino_gangster_02_174");
    m_unk_0[1].m_unk_C.push_back("vfx_misc_latino_gangster_02_175");

    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_4");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_7");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_10");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_13");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_16");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_19");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_22");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_25");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_28");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_31");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_34");
    m_unk_0[1].m_unk_18.push_back("vfx_misc_latinogangster2_39");

    m_unk_0[1].m_unk_24.push_back("vfx_misc_latinogangster2_4");
    m_unk_0[1].m_unk_24.push_back("vfx_misc_latinogangster2_13");
    m_unk_0[1].m_unk_24.push_back("vfx_misc_latinogangster2_16");
    m_unk_0[1].m_unk_24.push_back("vfx_misc_latinogangster2_28");
    m_unk_0[1].m_unk_24.push_back("vfx_misc_latinogangster2_31");

    m_unk_0[1].m_unk_3C.push_back("vfx_misc_latinogangster2_13");
    m_unk_0[1].m_unk_3C.push_back("vfx_misc_latinogangster2_25");

    m_unk_0[2].m_unk_0.push_back("vfx_misc_latino_gangster_03_177");
    m_unk_0[2].m_unk_0.push_back("vfx_misc_latino_gangster_03_178");
    m_unk_0[2].m_unk_0.push_back("vfx_misc_latino_gangster_03_179");
    m_unk_0[2].m_unk_0.push_back("vfx_misc_latino_gangster_03_180");

    m_unk_0[2].m_unk_C.push_back("vfx_misc_latino_gangster_03_181");
    m_unk_0[2].m_unk_C.push_back("vfx_misc_latino_gangster_03_182");
    m_unk_0[2].m_unk_C.push_back("vfx_misc_latino_gangster_03_183");

    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_5");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_8");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_11");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_14");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_17");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_20");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_23");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_26");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_32");
    m_unk_0[2].m_unk_18.push_back("vfx_misc_latinogangster3_35");

    m_unk_0[2].m_unk_24.push_back("vfx_misc_latinogangster3_8");
    m_unk_0[2].m_unk_24.push_back("vfx_misc_latinogangster3_14");
    m_unk_0[2].m_unk_24.push_back("vfx_misc_latinogangster3_20");
    m_unk_0[2].m_unk_24.push_back("vfx_misc_latinogangster3_26");

    m_unk_0[2].m_unk_3C.push_back("vfx_misc_latinogangster3_23");

    m_unk_0[3].m_unk_0.push_back("vfx_misc_latino_gangster_01_161");
    m_unk_0[3].m_unk_0.push_back("vfx_misc_latino_gangster_01_162");
    m_unk_0[3].m_unk_0.push_back("vfx_misc_latino_gangster_01_163");
    m_unk_0[3].m_unk_0.push_back("vfx_misc_latino_gangster_01_164");

    m_unk_0[3].m_unk_C.push_back("vfx_misc_latino_gangster_01_165");
    m_unk_0[3].m_unk_C.push_back("vfx_misc_latino_gangster_01_166");
    m_unk_0[3].m_unk_C.push_back("vfx_misc_latino_gangster_01_167");

    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_6");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_9");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_12");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_15");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_18");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_21");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_24");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_27");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_30");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_33");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_36");
    m_unk_0[3].m_unk_18.push_back("vfx_misc_latinogangster1_38");

    m_unk_0[3].m_unk_24.push_back("vfx_misc_latinogangster1_18");
    m_unk_0[3].m_unk_24.push_back("vfx_misc_latinogangster1_21");
    m_unk_0[3].m_unk_24.push_back("vfx_misc_latinogangster1_30");

    m_unk_0[3].m_unk_3C.push_back("vfx_misc_latinogangster1_6");
    m_unk_0[3].m_unk_3C.push_back("vfx_misc_latinogangster1_9");
    m_unk_0[3].m_unk_3C.push_back("vfx_misc_latinogangster1_24");

    m_unk_0[4].m_unk_0.push_back("vfx_misc_latino_gangster_02_169");
    m_unk_0[4].m_unk_0.push_back("vfx_misc_latino_gangster_02_170");
    m_unk_0[4].m_unk_0.push_back("vfx_misc_latino_gangster_02_171");
    m_unk_0[4].m_unk_0.push_back("vfx_misc_latino_gangster_02_172");

    m_unk_0[4].m_unk_C.push_back("vfx_misc_latino_gangster_02_173");
    m_unk_0[4].m_unk_C.push_back("vfx_misc_latino_gangster_02_174");
    m_unk_0[4].m_unk_C.push_back("vfx_misc_latino_gangster_02_175");

    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_4");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_7");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_10");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_13");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_16");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_19");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_22");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_25");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_28");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_31");
    m_unk_0[4].m_unk_18.push_back("vfx_misc_latinogangster2_34");

    m_unk_0[4].m_unk_24.push_back("vfx_misc_latinogangster2_4");
    m_unk_0[4].m_unk_24.push_back("vfx_misc_latinogangster2_13");
    m_unk_0[4].m_unk_24.push_back("vfx_misc_latinogangster2_16");
    m_unk_0[4].m_unk_24.push_back("vfx_misc_latinogangster2_28");
    m_unk_0[4].m_unk_24.push_back("vfx_misc_latinogangster2_31");

    m_unk_0[4].m_unk_3C.push_back("vfx_misc_latinogangster2_13");
    m_unk_0[4].m_unk_3C.push_back("vfx_misc_latinogangster2_25");

    m_unk_0[5].m_unk_0.push_back("vfx_misc_latino_gangster_03_177");
    m_unk_0[5].m_unk_0.push_back("vfx_misc_latino_gangster_03_178");
    m_unk_0[5].m_unk_0.push_back("vfx_misc_latino_gangster_03_179");
    m_unk_0[5].m_unk_0.push_back("vfx_misc_latino_gangster_03_180");

    m_unk_0[5].m_unk_C.push_back("vfx_misc_latino_gangster_03_181");
    m_unk_0[5].m_unk_C.push_back("vfx_misc_latino_gangster_03_182");
    m_unk_0[5].m_unk_C.push_back("vfx_misc_latino_gangster_03_183");

    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_5");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_8");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_11");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_14");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_17");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_20");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_23");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_26");
    m_unk_0[5].m_unk_18.push_back("vfx_misc_latinogangster3_32");

    m_unk_0[5].m_unk_24.push_back("vfx_misc_latinogangster3_8");
    m_unk_0[5].m_unk_24.push_back("vfx_misc_latinogangster3_14");
    m_unk_0[5].m_unk_24.push_back("vfx_misc_latinogangster3_20");
    m_unk_0[5].m_unk_24.push_back("vfx_misc_latinogangster3_26");

    m_unk_0[5].m_unk_3C.push_back("vfx_misc_latinogangster3_23");

    m_unk_0[6].m_unk_0.push_back("vfx_misc_barkley_149");
    m_unk_0[6].m_unk_0.push_back("vfx_misc_barkley_150");
    m_unk_0[6].m_unk_0.push_back("vfx_misc_barkley_151");
    m_unk_0[6].m_unk_0.push_back("vfx_misc_barkley_152");

    m_unk_0[6].m_unk_C.push_back("vfx_misc_barkley_153");

    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_86");
    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_87");
    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_88");
    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_89");
    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_90");
    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_91");
    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_92");
    m_unk_0[6].m_unk_18.push_back("vfx_misc_blackgangster_93");

    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_41");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_42");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_43");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_44");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_45");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_46");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_47");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_48");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_49");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_50");

    m_unk_0[7].m_unk_24.push_back("vfx_misc_junkie_47");
    m_unk_0[7].m_unk_24.push_back("vfx_misc_junkie_48");
    m_unk_0[7].m_unk_24.push_back("vfx_misc_junkie_49");
    m_unk_0[7].m_unk_24.push_back("vfx_misc_junkie_50");

    m_unk_0[7].m_unk_48.push_back("vfx_misc_junkie_43");
    m_unk_0[7].m_unk_48.push_back("vfx_misc_junkie_45");

    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_41");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_43");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_45");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_47");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_48");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_49");
    m_unk_0[7].m_unk_18.push_back("vfx_misc_junkie_50");

    m_unk_0[8].m_unk_24.push_back("vfx_misc_junkie_47");
    m_unk_0[8].m_unk_24.push_back("vfx_misc_junkie_48");
    m_unk_0[8].m_unk_24.push_back("vfx_misc_junkie_49");
    m_unk_0[8].m_unk_24.push_back("vfx_misc_junkie_50");

    m_unk_0[8].m_unk_48.push_back("vfx_misc_junkie_43");
    m_unk_0[8].m_unk_48.push_back("vfx_misc_junkie_45");

    m_unk_0[9].m_unk_18.push_back("vfx_misc_swatcop_278");
    m_unk_0[9].m_unk_18.push_back("vfx_misc_swatcop_279");
    m_unk_0[9].m_unk_18.push_back("vfx_misc_swatcop_280");
    m_unk_0[9].m_unk_18.push_back("vfx_misc_swatcop_281");
    m_unk_0[9].m_unk_18.push_back("vfx_misc_swatcop_282");
    m_unk_0[9].m_unk_18.push_back("vfx_misc_swatcop_283");

    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_257");
    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_259");

    m_unk_0[10].m_unk_18.push_back("vfx_misc_kannon_261");
    m_unk_0[10].m_unk_18.push_back("vfx_misc_kannon_262");
    m_unk_0[10].m_unk_18.push_back("vfx_misc_kannon_263");
    m_unk_0[10].m_unk_18.push_back("vfx_misc_kannon_264");

    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_257");
    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_258");
    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_259");
    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_261");
    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_262");
    m_unk_0[10].m_unk_24.push_back("vfx_misc_kannon_263");

    m_unk_0[10].m_unk_30.push_back("vfx_misc_kannon_185");
    m_unk_0[10].m_unk_30.push_back("vfx_misc_kannon_196");
    m_unk_0[10].m_unk_30.push_back("vfx_misc_kannon_204");

    m_unk_0[10].m_unk_48.push_back("vfx_misc_kannon_73");
    m_unk_0[10].m_unk_48.push_back("vfx_misc_kannon_74");
    m_unk_0[10].m_unk_48.push_back("vfx_misc_kannon_204");

    m_unk_0[10].m_unk_3C.push_back("vfx_misc_kannon_187");

    m_unk_0[10].m_unk_54.push_back("vfx_misc_kannon_318");
    m_unk_0[10].m_unk_54.push_back("vfx_misc_kannon_319");
    m_unk_0[10].m_unk_54.push_back("vfx_misc_kannon_320");
    m_unk_0[10].m_unk_54.push_back("vfx_misc_kannon_321");
    m_unk_0[10].m_unk_54.push_back("vfx_misc_kannon_322");
    m_unk_0[10].m_unk_54.push_back("vfx_misc_kannon_323");

    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_247");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_248");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_249");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_250");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_251");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_252");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_253");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_254");
    m_unk_0[11].m_unk_18.push_back("vfx_misc_barkley_255");

    m_unk_0[11].m_unk_24.push_back("vfx_misc_barkley_247");
    m_unk_0[11].m_unk_24.push_back("vfx_misc_barkley_248");
    m_unk_0[11].m_unk_24.push_back("vfx_misc_barkley_250");
    m_unk_0[11].m_unk_24.push_back("vfx_misc_barkley_251");
    m_unk_0[11].m_unk_24.push_back("vfx_misc_barkley_252");
    m_unk_0[11].m_unk_24.push_back("vfx_misc_barkley_254");
    m_unk_0[11].m_unk_24.push_back("vfx_misc_barkley_255");

    m_unk_0[11].m_unk_30.push_back("vfx_misc_barkley_191");
    m_unk_0[11].m_unk_30.push_back("vfx_misc_barkley_192");

    m_unk_0[11].m_unk_3C.push_back("vfx_misc_barkley_188");

    m_unk_0[11].m_unk_54.push_back("vfx_misc_barkley_324");
    m_unk_0[11].m_unk_54.push_back("vfx_misc_barkley_325");
    m_unk_0[11].m_unk_54.push_back("vfx_misc_barkley_326");

    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_275");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_266");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_267");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_268");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_269");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_270");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_271");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_272");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_273");
    m_unk_0[12].m_unk_18.push_back("vfx_misc_spalina_274");

    m_unk_0[12].m_unk_24.push_back("vfx_misc_spalina_267");
    m_unk_0[12].m_unk_24.push_back("vfx_misc_spalina_268");
    m_unk_0[12].m_unk_24.push_back("vfx_misc_spalina_271");
    m_unk_0[12].m_unk_24.push_back("vfx_misc_spalina_272");

    m_unk_0[12].m_unk_30.push_back("vfx_misc_spalina_193");
    m_unk_0[12].m_unk_30.push_back("vfx_misc_spalina_195");

    m_unk_0[12].m_unk_48.push_back("vfx_misc_spalina_75");
    m_unk_0[12].m_unk_48.push_back("vfx_misc_spalina_205");

    m_unk_0[12].m_unk_54.push_back("vfx_misc_spalina_327");
    m_unk_0[12].m_unk_54.push_back("vfx_misc_spalina_328");
    m_unk_0[12].m_unk_54.push_back("vfx_misc_spalina_329");
    m_unk_0[12].m_unk_54.push_back("vfx_misc_spalina_330");

    m_unk_0[13].m_unk_3C.push_back("vfx_misc_delgado_190");

    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_3");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_5");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_7");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_9");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_10");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_12");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_13");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_14");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_15");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_16");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_17");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_19");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_20");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_22");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_26");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_27");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_28");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_29");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_30");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_31");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_32");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_33");
    m_unk_0[14].m_unk_18.push_back("vfx_level12_eldiablo_34");

    m_unk_0[14].m_unk_24.push_back("vfx_level12_eldiablo_10");
    m_unk_0[14].m_unk_24.push_back("vfx_level12_eldiablo_11");
    m_unk_0[14].m_unk_24.push_back("vfx_level12_eldiablo_20");
    m_unk_0[14].m_unk_24.push_back("vfx_level12_eldiablo_21");
    m_unk_0[14].m_unk_24.push_back("vfx_level12_eldiablo_22");

    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_3");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_5");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_7");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_9");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_10");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_12");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_13");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_14");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_15");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_16");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_17");
    m_unk_0[15].m_unk_18.push_back("vfx_level12_eldiablo_19");

    m_unk_0[16].m_unk_18.push_back("vfx_level12_eldiablo_20");
    m_unk_0[16].m_unk_18.push_back("vfx_level12_eldiablo_22");

    m_unk_0[17].m_unk_18.push_back("vfx_level12_eldiablo_26");
    m_unk_0[17].m_unk_18.push_back("vfx_level12_eldiablo_27");
    m_unk_0[17].m_unk_18.push_back("vfx_level12_eldiablo_29");
    m_unk_0[17].m_unk_18.push_back("vfx_level12_eldiablo_31");
    m_unk_0[17].m_unk_18.push_back("vfx_level12_eldiablo_33");
    m_unk_0[17].m_unk_18.push_back("vfx_level12_eldiablo_34");
}

void EnemySoundsManager::PlayHurtSound(int enemyType, glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_0;
    if (sounds.empty())
        return;
    if (m_unk_72C < m_unk_728)
        return;

    m_unk_72C = 0;
    int soundIndex = getRand(0, static_cast<int>(sounds.size()) - 1);
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlayDieSound(int enemyType, glitch::core::vector3df position,
                                      CGameObject *object)
{
    if (m_unk_758 == object) {
        const char *stoppedSound = m_unk_764.c_str();
        if (!VoxSoundManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
        }
        VoxSoundManager::Singleton->StopByHandleId(stoppedSound, m_unk_75C, 5);
    }

    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_C;
    if (sounds.empty())
        return;

    int soundIndex = getRand(0, static_cast<int>(sounds.size()) - 1);
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlayKillSound(int enemyType, glitch::core::vector3df position, int entityId)
{
    if (m_unk_0[enemyType].m_unk_24.empty()) {
        return;
    }

    if (m_unk_754 == entityId) {
        const char *currentTalk = m_unk_0[m_unk_750].m_unk_18[m_unk_74C].c_str();
        if (GetSoundManager()->IsPlaying(currentTalk)) {
            return;
        }
    }

    int index = getRand(0, static_cast<int>(m_unk_0[enemyType].m_unk_24.size()) - 1);
    if (m_unk_730 >= 0) {
        m_unk_738 = index;
        m_unk_73C = enemyType;
        m_unk_740 = position;
        return;
    }

    const char *soundName = m_unk_0[enemyType].m_unk_24[index].c_str();
    GetSoundManager()->Play(soundName, position, 0, false);
}

void EnemySoundsManager::PlaySupportSound(int enemyType, glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_30;
    if (sounds.empty())
        return;
    if (m_unk_724 < m_unk_720)
        return;

    m_unk_724 = 0;
    int soundIndex = getRand(0, static_cast<int>(sounds.size()) - 1);
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlayHelpSound(int enemyType, int soundIndex,
                                       glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_48;
    if (sounds.empty())
        return;
    if (m_unk_724 < m_unk_720)
        return;

    m_unk_724 = 0;
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::PlaySorrowSound(int enemyType, glitch::core::vector3df position)
{
    if (m_unk_0[enemyType].m_unk_3C.empty())
        return;

    int soundIndex = getRand(
        0, static_cast<int>(m_unk_0[enemyType].m_unk_3C.size()) - 1);
    m_unk_730 = soundIndex;
    int tmp0 = (int)enemyType;
    m_unk_734 = tmp0;

    const char *sound = m_unk_0[((int)enemyType)].m_unk_3C[((int)soundIndex)].c_str();
    if (!VoxSoundManager::Singleton) printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play((const char*)sound, position, 0, false);
}

void EnemySoundsManager::PlayWeaponSound(int enemyType, glitch::core::vector3df position)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_54;
    if (sounds.empty())
        return;

    int soundIndex, tmp0 = getRand(0, static_cast<int>(sounds.size()) - 1);
    soundIndex = tmp0;
    const char *sound = sounds[soundIndex].c_str();
    if (!VoxSoundManager::Singleton) printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Play(sound, position, 0, false);
}

void EnemySoundsManager::StopCurrentTalkSound(int talkerId)
{
    if (m_unk_754 != talkerId)
        return;

    const char *sound = m_unk_0[m_unk_750].m_unk_18[m_unk_74C].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 61,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager::Singleton->Stop(sound, 0);

    m_unk_754 = -1;
    m_unk_74C = -1;
    m_unk_750 = -1;
}

void EnemySoundsManager::Update(int value)
{
    m_unk_724 = m_unk_724 + value;
    m_unk_72C = m_unk_72C + value;
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (m_unk_738 <= -1) {
        return;
    }
    char *text = const_cast<char *>(m_unk_0[m_unk_734].m_unk_3C[m_unk_730].c_str());
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager *voxSoundManager2 = *voxSoundManager;
    if (voxSoundManager2->IsPlaying(text)) {
        return;
    }
    char *text2 = const_cast<char *>(m_unk_0[m_unk_73C].m_unk_24[m_unk_738].c_str());
    if (!*voxSoundManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Play(text2, m_unk_740, 0, 0);
    m_unk_738 = -1;
    m_unk_730 = -1;
}

int EnemySoundsManager::GetRandomHelpSoundIndex(int enemyType)
{
    const std::vector<std::string> &sounds = m_unk_0[enemyType].m_unk_48;
    if (sounds.empty())
        return -1;

    int ret0, tmp0 = getRand(0, static_cast<int>(sounds.size()) - 1);
    ret0 = tmp0;
    return ret0;
}

void EnemySoundsManager::PlayTalkSound(int groupIndex, glitch::core::vector3df pos, int entityId, CGameObject *obj, bool isLoop)
{
    m_unk_758 = obj;
    if (CLevel::GetLevel()->m_unk_6C.compare("mexico_jungle.lvc") == 0) {
        switch (groupIndex) {
        case 0: groupIndex = 3; break;
        case 1: groupIndex = 4; break;
        case 2: groupIndex = 5; break;
        case 7: groupIndex = 8; break;
        }
    }
    if (m_unk_0[groupIndex].m_unk_18.empty() || m_unk_724 < m_unk_720)
        return;

    m_unk_724 = 0;
    int idx = getRand(0, static_cast<int>(m_unk_0[groupIndex].m_unk_18.size()) - 1);
    if (entityId != -1) {
        m_unk_754 = entityId;
        m_unk_750 = groupIndex;
        m_unk_74C = idx;
    }
    m_unk_764 = m_unk_0[groupIndex].m_unk_18[idx];
    const char *soundName = m_unk_0[groupIndex].m_unk_18[idx].c_str();
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    m_unk_75C = VoxSoundManager::Singleton->Play(soundName, pos, 0, isLoop);
}
