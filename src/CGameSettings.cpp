#include "glitch/ps/PSConstants.h"
#include "game/CGameSettings.h"
#include "game/Application.h"
#include "game/CLevel.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

typedef const struct __CFString *CFStringRef;
typedef struct __TISInputSource *TISInputSourceRef;
extern "C" {
TISInputSourceRef TISCopyCurrentKeyboardInputSource();
}
extern "C" {
void *TISGetInputSourceProperty(TISInputSourceRef, CFStringRef);
}
extern "C" {
extern const CFStringRef kTISPropertyLocalizedName;
}
extern "C" {
long CFStringGetLength(CFStringRef);
}
extern "C" {
unsigned char CFStringGetCString(CFStringRef, char *, long, unsigned int);
}
void GetSaveFilePath(char *, const char *);
extern glitch::IDevice *g_device;
enum
{
    SETTINGS_VERSION = 60,

    KEYBOARD_QWERTY = 1,
    KEYBOARD_AZERTY = 2,

    kCFStringEncodingUTF8 = 0x08000100
};
#define SETTINGS_FILE "settings.sav"

CGameSettings *CGameSettings::Singleton = 0;
int detectKeyboardDistribution();

bool CGameSettings::Load()
{
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(SETTINGS_FILE);
    if (!file)
        return false;

    int version;
    file->read(&version, sizeof(version));
    if (version != SETTINGS_VERSION) {
        file->drop();
        Delete();
        return false;
    }


    file->read(&m_unk_0, sizeof(m_unk_0));
    file->read(&m_unk_13, sizeof(m_unk_13));
    file->read(&m_unk_15, sizeof(m_unk_15));
    file->read(&m_unk_18, sizeof(m_unk_18));
    file->read(&m_unk_1C, sizeof(m_unk_1C));

    int count;
    file->read(&count, sizeof(count));
    for (int i = 0; i < count; ++i) {
        bool value;
        file->read(&value, sizeof(value));
        m_unk_20.push_back(value);
    }

    file->read(&m_unk_34, sizeof(m_unk_34));
    file->read(&m_unk_40, sizeof(m_unk_40));
    file->read(&m_unk_38, sizeof(m_unk_38));
    file->read(&m_unk_3C, sizeof(m_unk_3C));
    file->read(&m_unk_1D, sizeof(m_unk_1D));
    file->read(&m_unk_1E, sizeof(m_unk_1E));
    file->read(&m_unk_1F, sizeof(m_unk_1F));
    file->read(&m_unk_44, sizeof(m_unk_44));
    file->read(&m_unk_48, sizeof(m_unk_48));
    file->read(&m_unk_4C, sizeof(m_unk_4C));
    file->read(&m_unk_50, sizeof(m_unk_50));
    file->read(&m_unk_51, sizeof(m_unk_51));
    file->read(&m_unk_54, sizeof(m_unk_54));
    file->read(&m_unk_58, sizeof(m_unk_58));
    file->read(&m_unk_5D, sizeof(m_unk_5D));
    file->read(&Application::GetInstance()->m_unk_88, sizeof(int));
    file->read(&m_unk_5E, sizeof(m_unk_5E));
    file->read(&m_unk_5A0, sizeof(m_unk_5A0));
    file->read(&m_unk_5A1, sizeof(m_unk_5A1));
    file->read(&m_unk_5A4, sizeof(m_unk_5A4));
    file->read(&m_unk_5A8, sizeof(m_unk_5A8));
    file->read(&m_unk_5F, sizeof(m_unk_5F));
    file->read(&m_unk_60, sizeof(m_unk_60));
    file->read(&m_unk_61, sizeof(m_unk_61));
    file->read(&m_unk_6C, sizeof(m_unk_6C));
    file->read(&m_unk_6D, sizeof(m_unk_6D));
    file->read(&m_unk_70, sizeof(m_unk_70));
    file->read(&m_unk_74, sizeof(m_unk_74));
    file->read(&m_unk_75, sizeof(m_unk_75));
    file->read(&m_unk_78, sizeof(m_unk_78));
    file->read(m_unk_7C, sizeof(m_unk_7C));
    file->read(m_unk_B8, sizeof(m_unk_B8));
    file->read(m_unk_130, sizeof(m_unk_130));
    file->read(&m_unk_4F0, 15 * sizeof(int));
    file->read(&m_unk_52C, 15 * sizeof(int));
    file->read(&CLevel::s_bDebugCol, sizeof(CLevel::s_bDebugCol));
    file->read(&m_unk_568, sizeof(m_unk_568));
    file->read(&m_unk_56C, sizeof(m_unk_56C));
    file->read(&m_unk_570, sizeof(m_unk_570));
    file->read(&m_unk_574, sizeof(m_unk_574));
    file->read(&m_unk_578, sizeof(m_unk_578));
    file->read(&m_unk_57C, sizeof(m_unk_57C));
    file->read(&m_unk_580, sizeof(m_unk_580));
    file->read(&m_unk_584, sizeof(m_unk_584));
    file->read(&m_unk_588, sizeof(m_unk_588));
    file->read(&m_unk_58C, sizeof(m_unk_58C));
    file->read(&m_unk_590, sizeof(m_unk_590));
    file->read(&m_unk_594, sizeof(m_unk_594));
    file->read(&m_unk_598, sizeof(m_unk_598));
    file->read(&m_unk_59C, sizeof(m_unk_59C));
    file->drop();

    Application::GetInstance()->UpdateLeftHanded();
    Application::GetInstance()->SetOrientation(m_unk_0);
    return true;
}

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
    if (detectKeyboardDistribution() == KEYBOARD_AZERTY) {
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

int detectKeyboardDistribution()
{
    TISInputSourceRef source = TISCopyCurrentKeyboardInputSource();
    CFStringRef name = static_cast<CFStringRef>(TISGetInputSourceProperty(source, kTISPropertyLocalizedName));
    char *text = static_cast<char *>(malloc(CFStringGetLength(name)));
    CFStringGetCString(name, text, 256, kCFStringEncodingUTF8);
    if (!strstr(text, "French"))
        return KEYBOARD_QWERTY;
    free(text);
    return KEYBOARD_AZERTY;
}

bool CGameSettings::Delete()
{
    char filename[512];
    GetSaveFilePath(filename, "settings.sav");
    return remove(filename) == 0;
}

bool CGameSettings::Save()
{
    glitch::io::IWriteFile *file = g_device->m_fileSystem->createAndWriteFile(SETTINGS_FILE, false);
    if (!file)
        return false;

    int version = SETTINGS_VERSION;
    file->write(&version, sizeof(version));
    file->write(&m_unk_0, sizeof(m_unk_0));
    file->write(&m_unk_13, sizeof(m_unk_13));
    file->write(&m_unk_15, sizeof(m_unk_15));
    file->write(&m_unk_18, sizeof(m_unk_18));
    file->write(&m_unk_1C, sizeof(m_unk_1C));

    int count = m_unk_20.size();
    file->write(&count, sizeof(count));
    for (int i = 0; i < count; ++i) {
        bool value = m_unk_20[i];
        file->write(&value, sizeof(value));
    }

    file->write(&m_unk_34, sizeof(m_unk_34));
    file->write(&m_unk_40, sizeof(m_unk_40));
    file->write(&m_unk_38, sizeof(m_unk_38));
    file->write(&m_unk_3C, sizeof(m_unk_3C));
    file->write(&m_unk_1D, sizeof(m_unk_1D));
    file->write(&m_unk_1E, sizeof(m_unk_1E));
    file->write(&m_unk_1F, sizeof(m_unk_1F));
    file->write(&m_unk_44, sizeof(m_unk_44));
    file->write(&m_unk_48, sizeof(m_unk_48));
    file->write(&m_unk_4C, sizeof(m_unk_4C));
    file->write(&m_unk_50, sizeof(m_unk_50));
    file->write(&m_unk_51, sizeof(m_unk_51));
    file->write(&m_unk_54, sizeof(m_unk_54));
    file->write(&m_unk_58, sizeof(m_unk_58));
    file->write(&m_unk_5D, sizeof(m_unk_5D));
    file->write(&Application::GetInstance()->m_unk_88, sizeof(int));
    file->write(&m_unk_5E, sizeof(m_unk_5E));
    file->write(&m_unk_5A0, sizeof(m_unk_5A0));
    file->write(&m_unk_5A1, sizeof(m_unk_5A1));
    file->write(&m_unk_5A4, sizeof(m_unk_5A4));
    file->write(&m_unk_5A8, sizeof(m_unk_5A8));
    file->write(&m_unk_5F, sizeof(m_unk_5F));
    file->write(&m_unk_60, sizeof(m_unk_60));
    file->write(&m_unk_61, sizeof(m_unk_61));
    file->write(&m_unk_6C, sizeof(m_unk_6C));
    file->write(&m_unk_6D, sizeof(m_unk_6D));
    file->write(&m_unk_70, sizeof(m_unk_70));
    file->write(&m_unk_74, sizeof(m_unk_74));
    file->write(&m_unk_75, sizeof(m_unk_75));
    file->write(&m_unk_78, sizeof(m_unk_78));
    file->write(m_unk_7C, sizeof(m_unk_7C));
    file->write(m_unk_B8, sizeof(m_unk_B8));
    file->write(m_unk_130, sizeof(m_unk_130));
    file->write(&m_unk_4F0, 15 * sizeof(int));
    file->write(&m_unk_52C, 15 * sizeof(int));
    file->write(&CLevel::s_bDebugCol, sizeof(CLevel::s_bDebugCol));
    file->write(&m_unk_568, sizeof(m_unk_568));
    file->write(&m_unk_56C, sizeof(m_unk_56C));
    file->write(&m_unk_570, sizeof(m_unk_570));
    file->write(&m_unk_574, sizeof(m_unk_574));
    file->write(&m_unk_578, sizeof(m_unk_578));
    file->write(&m_unk_57C, sizeof(m_unk_57C));
    file->write(&m_unk_580, sizeof(m_unk_580));
    file->write(&m_unk_584, sizeof(m_unk_584));
    file->write(&m_unk_588, sizeof(m_unk_588));
    file->write(&m_unk_58C, sizeof(m_unk_58C));
    file->write(&m_unk_590, sizeof(m_unk_590));
    file->write(&m_unk_594, sizeof(m_unk_594));
    file->write(&m_unk_598, sizeof(m_unk_598));
    file->write(&m_unk_59C, sizeof(m_unk_59C));
    file->drop();
    return true;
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
