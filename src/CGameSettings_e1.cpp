// CGameSettings_e1.cpp
#include "game/CGameSettings.h"

#include <stdio.h>

int detectKeyboardDistribution();
void GetSaveFilePath(char *, const char *);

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
