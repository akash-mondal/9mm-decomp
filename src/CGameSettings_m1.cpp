#include "game/CGameSettings.h"
#include <cstdio>

CGameSettings *CGameSettings::Singleton = 0;

CGameSettings::CGameSettings()
    : m_unk_5C(false)
{
    if (Singleton) {
        std::printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x3d,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameSettings.cpp");
    }
    Singleton = this;

    m_unk_0 = static_cast<glitch::video::E_ORIENTATION>(0);
    m_unk_13 = false;
    m_unk_14 = false;
    m_unk_15 = false;
    m_unk_18 = 4;
    m_unk_1C = true;
    m_unk_3C = 1.0f;
    m_unk_34 = 0.8f;
    m_unk_40 = 0.8f;
    m_unk_38 = 0.8f;
    m_unk_4 = true;
    m_unk_8 = 0;
    m_unk_C = false;
    m_unk_D = false;
    m_unk_E = false;
    m_unk_F = false;
    m_unk_10 = false;
    m_unk_11 = false;
    m_unk_12 = false;
    m_unk_1D = true;
    m_unk_1E = false;
    m_unk_1F = true;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = false;
    m_unk_51 = false;
    m_unk_54 = 1.0f;
    m_unk_58 = 0;
    m_unk_5D = false;
    m_unk_5E = true;
    m_unk_5F = false;
    m_unk_60 = false;
    m_unk_61 = true;
    m_unk_6C = false;
    m_unk_6D = false;
    m_unk_70 = 1.0f;
    m_unk_74 = true;
    m_unk_75 = false;
    m_unk_78 = -1;

    for (int i = 0; i < 15; ++i) {
        m_unk_7C[i] = -1;
        m_unk_B8[i][0] = -1;
        m_unk_B8[i][1] = -1;
        for (int j = 0; j < 16; ++j) {
            m_unk_130[i][j] = -1;
        }
    }

    SetDefaultKeyboardControls();

    m_unk_52C = 7;
    m_unk_530 = 3;
    m_unk_534 = 6;
    m_unk_538 = 5;
    m_unk_53C = 1;
    m_unk_540 = 4;
    m_unk_544 = 2;
    m_unk_548 = 0;
    m_unk_54C = 0xe;
    m_unk_550 = 0xf;
    m_unk_554 = -1;
    m_unk_558 = -1;
    m_unk_55C = -1;
    m_unk_560 = -1;
    m_unk_564 = 9;
    m_unk_62 = false;
    m_unk_5A0 = false;
    m_unk_5A1 = false;
    m_unk_5A4 = 0;
    m_unk_5A8 = 0;
    m_unk_64 = 90.0f;
    m_unk_68 = 0;
    m_unk_568 = -1;
    m_unk_56C = -1;
    m_unk_570 = -1;
    m_unk_574 = -1;
    m_unk_578 = 0xc;
    m_unk_57C = 0;
    m_unk_580 = 0;
    m_unk_584 = 1;
    m_unk_588 = 0x14;
    m_unk_58C = 1;
    m_unk_590 = 0x32;
    m_unk_594 = 0xc;
    m_unk_598 = 0;
    m_unk_59C = 1;
}
