#include "game/CGameSettings.h"
#include "game/Application.h"
#include <stdio.h>
#include <cstdio>

int detectKeyboardDistribution();
void GetSaveFilePath(char *, const char *);
CGameSettings *CGameSettings::Singleton = 0;

void CGameSettings::InitGamepad()
{
    if (Application::GetInstance()->m_unk_B0 != -1) {
        Application *application = Application::GetInstance();
        int slot = 0;

        for (; slot < 15; ++slot) {
            if (application->m_unk_B0 == m_unk_7C[slot])
                break;
        }

        if (slot == 15)
            slot = -1;

        m_unk_78 = slot;
    }
}

int CGameSettings::FindGamepadMapFreeSlot()
{
    int slot = 0;
    while (slot != 15) {
        if (m_unk_7C[slot] == -1)
            return slot;
        ++slot;
    }
    return -1;
}

bool CGameSettings::IsGamepadMapped(long value)
{
    const long mappedValue = value;
    if (mappedValue == -1)
        return false;

    int slot = 0;
    while (slot != 15) {
        if (mappedValue == m_unk_7C[slot])
            break;
        ++slot;
    }
    if (slot == 15)
        return false;

    int button = 0;
    while (button != 16) {
        if (m_unk_130[slot][button] == -1)
            return false;
        ++button;
    }
    return true;
}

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

void CGameSettings::SetDefaultKeyboardControls()
{
    if (detectKeyboardDistribution() == 2) {
        m_unk_4F0 = 0x0d;
        m_unk_4F4 = 0x52;
        m_unk_4F8 = 0x41;
        m_unk_4FC = 0x20;
        m_unk_500 = 0x46;
        m_unk_504 = 0x10;
        m_unk_508 = 0x43;
        m_unk_50C = 0x45;
        m_unk_510 = 0x31;
        m_unk_514 = 0x32;
        m_unk_518 = 0x5a;
        m_unk_51C = 0x53;
        m_unk_520 = 0x51;
    } else {
        m_unk_4F0 = 0x0d;
        m_unk_4F4 = 0x52;
        m_unk_4F8 = 0x51;
        m_unk_4FC = 0x20;
        m_unk_500 = 0x46;
        m_unk_504 = 0x10;
        m_unk_508 = 0x43;
        m_unk_50C = 0x45;
        m_unk_510 = 0x31;
        m_unk_514 = 0x32;
        m_unk_518 = 0x57;
        m_unk_51C = 0x53;
        m_unk_520 = 0x41;
    }
    m_unk_524 = 0x44;
    m_unk_528 = 0x1b;
}

bool CGameSettings::Delete()
{
    char filename[512];
    GetSaveFilePath(filename, "settings.sav");
    return remove(filename) == 0;
}

void CGameSettings::SetDefaultGamepadControls()
{
    m_unk_52C = 7;
    m_unk_530 = 3;
    m_unk_534 = 6;
    m_unk_538 = 5;
    m_unk_53C = 1;
    m_unk_540 = 4;
    m_unk_544 = 2;
    m_unk_548 = 0;
    m_unk_54C = 0x0e;
    m_unk_550 = 0x0f;
    m_unk_554 = -1;
    m_unk_558 = -1;
    m_unk_55C = -1;
    m_unk_560 = -1;
    m_unk_564 = 9;
}

void CGameSettings::EraseGamepadMappingSlot(int slot)
{
    for (int button = 0; button != 16; ++button)
        m_unk_130[slot][button] = -1;
}

int CGameSettings::GetBtnIDfromCurrentGamepad(int button)
{
    for (int index = 0; index != 16; ++index) {
        if (m_unk_130[m_unk_78][index] == button)
            return index;
    }
    return -1;
}

int CGameSettings::FindGamepadMapSlot(long value)
{
    int slot = 0;
    while (slot != 15) {
        if (m_unk_7C[slot] == value)
            return slot;
        ++slot;
    }
    return -1;
}

void CGameSettings::OnReviewIgnored()
{
    m_unk_5A0 = true;
}

void CGameSettings::OnReviewGiven()
{
    m_unk_5A1 = true;
}

void CGameSettings::OnReviewLater()
{
    m_unk_5A4 = 0;
    m_unk_5A8 = 0;
}

void CGameSettings::IncreaseCompletedLevelsCounter()
{
    ++m_unk_5A4;
}

bool CGameSettings::ShouldShowReview()
{
    if (m_unk_5A0 || m_unk_5A1)
        return false;
    if (m_unk_5A4 <= 5)
        return m_unk_5A8 > 3;
    return true;
}
