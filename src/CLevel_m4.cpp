#include "glitch/ps/PSConstants.h"
#include "glitch/video/IRenderTarget.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/IDevice.h"
#include "Menus/HudState.h"
#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CAIController.h"
#include "game/CBulletTime.h"
#include "game/CGameObject.h"
#include "game/CGameProgress.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CPVSCellSpace.h"
#include "game/CTrophyManager.h"
#include "game/CWeaponManager.h"
#include "game/CZonesManager.h"
#include "game/FingerSlideTrace.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/PlayerComponent.h"
#include "game/QuickTapMinigame.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/SColor.h"
#include <cmath>
#include <cstdio>

struct SceneMgrCamLike
{
    char pad_0[0xe4];
    void *activeCam;
};

extern int g_ScreenW;
extern int g_ScreenH;
extern C9mmSceneManager *g_sceneManager;
extern float GetDeviceScaleFactor();

extern glitch::IDevice *g_device;

static inline glitch::video::SColor makeSColor(unsigned int argb)
{
    glitch::video::SColor col;
    col.Red = static_cast<unsigned char>(argb & 0xff);
    col.Green = static_cast<unsigned char>((argb >> 8) & 0xff);
    col.Blue = static_cast<unsigned char>((argb >> 16) & 0xff);
    col.Alpha = static_cast<unsigned char>((argb >> 24) & 0xff);
    return col;
}

static inline Menus::HudState *getHud()
{
    return static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud());
}

void CLevel::LoadPVS()
{
    glitch::core::stringc fileName = g_device->m_fileSystem->getFileBasename(m_unk_6C, false);
    fileName.append(".pvs");
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(fileName.c_str());
    if (!file) {
        m_unk_320 = false;
        return;
    }
    m_unk_320 = true;

    glitch::core::vector3df origin;
    glitch::core::vector3df axisX;
    glitch::core::vector3df axisY;
    glitch::core::vector3df axisZ;
    file->read(&origin, sizeof(origin));
    file->read(&axisX, sizeof(axisX));
    file->read(&axisY, sizeof(axisY));
    file->read(&axisZ, sizeof(axisZ));
    unsigned int countX, countY, countZ;
    file->read(&countX, sizeof(countX));
    file->read(&countY, sizeof(countY));
    file->read(&countZ, sizeof(countZ));
    m_cpvsCellSpace = CPVSCellSpace(origin, axisX, axisY, axisZ, countX, countY, countZ);

    unsigned int objectCount;
    file->read(&objectCount, sizeof(objectCount));
    m_unk_300.clear();
    unsigned int index, low, high;
    for (unsigned int i = 0; i < objectCount; ++i) {
        file->read(&index, sizeof(index));
        file->read(&low, sizeof(low));
        file->read(&high, sizeof(high));
        const unsigned long long key = (static_cast<unsigned long long>(high) << 32) | low;
        m_unk_300[key] = index;
    }

    unsigned int unused0, unused1, wordCount;
    file->read(&unused0, sizeof(unused0));
    file->read(&unused1, sizeof(unused1));
    file->read(&wordCount, sizeof(wordCount));
    m_unk_2F4.resize(wordCount);
    for (unsigned int i = 0; i < wordCount; ++i) {
        unsigned int value;
        file->read(&value, sizeof(value));
        m_unk_2F4[i] = value;
    }
    if (m_unk_300.size() < 32) {
        m_unk_2E8.resize(wordCount);
        for (unsigned int i = 0; i < wordCount; ++i) {
            unsigned long long value;
            file->read(&value, sizeof(value));
            m_unk_2E8[i] = value;
        }
    } else {
        m_unk_2DC.resize(wordCount);
        for (unsigned int i = 0; i < wordCount; ++i) {
            unsigned long long value;
            file->read(&value, sizeof(value));
            m_unk_2DC[i] = value;
        }
    }
    file->drop();

    m_unk_318 = -1;
    m_unk_31C = -1;
}

void CLevel::RespawnInit()
{
    m_unk_120 = 0;
    m_unk_54 = 0;
    m_unk_19C = false;
    GetZonesManager()->Reset();

    if (CLuaScriptManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
    CLuaScriptManager::Singleton->Init();

    Reset();

    if (CAIController::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x27, "../../src/Gameplay/Core/AI/AIController.h");
    CAIController::Singleton->Reset();

    if (CZonesManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    CZonesManager::Singleton->Init();

    GetPlayer()->ResetObject();
    GetPlayer()->Init(0);
    Application::GetInstance()->Load();
    g_sceneManager->switchToNormalCamera();

    if (!CLevel::GetLevel()->GetPlayerComponent()->IsWatchingCinematic())
    {
        ShowAllControls(true);
        getHud()->ShowCrosshair(true);
        FlashManager::GetInstance()->SetButtonVisible(0xb, false);
        m_unk_52 = false;
        EndCinematicEffect(0);
        FlashManager::GetInstance()->SetButtonVisible(10, false);
    }

    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    if (!VoxSoundManager::Singleton->m_unk_B1)
        VoxSoundManager::Singleton->ResumeAllSounds();

    if (QuickTapMinigame::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x12, "../../src/Game/Gameplay/QuickTapMinigame.h");
    QuickTapMinigame::Singleton->Reset();
}

char CLevel::Save(CMemoryStream *stream)
{
    stream->Write(m_unk_30);
    stream->Write(static_cast<bool>(CLevel::s_bHideInterface));

    stream->Write(m_fogColor.Alpha);
    stream->Write(m_fogColor.Red);
    stream->Write(m_fogColor.Green);
    stream->Write(m_fogColor.Blue);
    stream->Write(m_unk_64);
    stream->Write(m_unk_68);
    stream->Write(m_unk_5C);
    stream->Write(0xa00b);

    if (CBulletTime::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    CBulletTime::Singleton->SaveSave(stream);

    if (CZonesManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    CZonesManager::Singleton->SaveSave(stream);

    GetPlayer()->SaveSave(stream);
    m_weaponManager->SaveSave(stream);

    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Save(stream);

    std::list<CGameObject *> *savedList = reinterpret_cast<std::list<CGameObject *> *>(&m_unk_22C);
    stream->WriteInt(static_cast<int>(savedList->size()));
    for (std::list<CGameObject *>::iterator it = savedList->begin(); it != savedList->end(); ++it)
    {
        stream->WriteInt((*it)->m_unk_7C);
        (*it)->SaveSave(stream);
    }

    stream->Write(m_unk_254);

    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_trophyManager.SaveCheckpoint(*stream);

    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_unk_4 = m_unk_334;

    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->Save();

    static_cast<Menus::HudState *>(FlashManager::GetInstance()->GetHud())->ShowCheckpoint();
    return true;
}

char CLevel::Load(CMemoryStream *stream)
{
    int levelId;
    stream->Read(levelId);
    stream->Read(reinterpret_cast<bool &>(CLevel::s_bHideInterface));

    glitch::video::SColor fogColor;
    stream->Read(fogColor.Alpha);
    stream->Read(fogColor.Red);
    stream->Read(fogColor.Green);
    stream->Read(fogColor.Blue);
    SetFogColor(fogColor);

    float fogNear;
    float fogFar;
    stream->Read(fogNear);
    stream->Read(fogFar);
    SetFogDistance(fogNear, fogFar);

    if (m_unk_30 == 0)
        m_unk_30 = levelId;

    stream->Read(m_unk_5C);
    int desc;
    stream->Read(desc);
    if (desc != 0xa00b)
        printf("assert %s failed(%d) %s\n", "lev == LEVEL_DESCRIPTOR && \"BAD SAVE !!!\"", 0x79,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Level/Level_SAVE.cpp");

    if (CBulletTime::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x10, "../../src/Game/Gameplay/BulletTime.h");
    CBulletTime::Singleton->SaveLoad(stream);

    if (CZonesManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x56, "../../src/Gameplay/Core/Zones/ZonesManager.h");
    CZonesManager::Singleton->SaveLoad(stream);

    GetPlayer()->SaveLoad(stream);
    m_weaponManager->SaveLoad(stream);

    if (VoxSoundManager::Singleton == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "../../src/IO/Audio/VoxSoundManager.h");
    VoxSoundManager::Singleton->Load(stream);

    int savedCount = stream->ReadInt();
    std::list<CGameObject *> *savedList = reinterpret_cast<std::list<CGameObject *> *>(&m_unk_22C);
    savedList->clear();

    for (int i = 0; i != savedCount; ++i)
    {
        CGameObject *obj = GetElementById(stream->ReadInt(), true, false);
        obj->Init(0);
        obj->SaveLoad(stream);
    }

    stream->Read(m_unk_254);

    if (CGameProgress::Singleton[0] == 0)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x1b, "../../src/GameProgress.h");
    CGameProgress::Singleton[0]->m_trophyManager.LoadCheckpoint(*stream);

    return true;
}

bool CLevel::GetScreenCoordinatesFrom3DPosition(const glitch::core::vector3df &pos, int &outX, int &outY)
{
    outX = -1;
    outY = -1;

    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    void *cam = reinterpret_cast<SceneMgrCamLike *>(g_sceneManager)->activeCam;
    if (!cam)
        return false;

    float zDiv;
    glitch::video::IRenderTarget *target = driver->m_unk_A0.back().get();
    int h = target->m_unk_C.Height;
    int w = target->m_unk_C.Width;

    typedef const glitch::core::matrix4 &(*GetMatFn)(void *);
    const glitch::core::matrix4 &proj = (*reinterpret_cast<GetMatFn **>(cam))[0xf8 / 4](cam);
    glitch::core::matrix4 trans(proj, glitch::core::matrix4::E_CONSTRUCTOR_1);
    const glitch::core::matrix4 &view = (*reinterpret_cast<GetMatFn **>(cam))[0xfc / 4](cam);
    trans *= view;

    float v[4] = {pos.X, pos.Y, pos.Z, 1.0f};
    trans.multiplyWith1x4Matrix(v);

    if (v[3] < 0.0f)
        return false;

    zDiv = 1.0f;
    if (v[3] != 0.0f)
        zDiv = 1.0f / v[3];

    int halfW = static_cast<int>(static_cast<float>(w) * 0.5f);
    int halfH = static_cast<int>(static_cast<float>(h) * 0.5f);
    outX = halfW + static_cast<int>(floorf(static_cast<float>(halfW) * v[0] * zDiv + 0.5f));
    outY = halfH - static_cast<int>(floorf(static_cast<float>(halfH) * (v[1] * zDiv) + 0.5f));

    outX = static_cast<int>(static_cast<float>(outX) / GetDeviceScaleFactor());
    outY = static_cast<int>(static_cast<float>(outY) / GetDeviceScaleFactor());
    return true;
}

void CLevel::Render2D()
{
    if (m_unk_150.m_unk_C > 0.0f) {
        Application::GetInstance()->DrawRectangle(m_unk_150.toSColor(), glitch::core::recti(0, 0, g_ScreenW, g_ScreenH));
    }

    if (!Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(1) &&
        !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(0x11))
        return;

    const int lineHeight = GetCinematicLineHeight();
    if (lineHeight > 0)
        Application::GetInstance()->DrawRectangle(glitch::video::SColor(0xff, 0, 0, 0), glitch::core::recti(0, 0, g_ScreenW, lineHeight));

    if ((m_unk_A0 > 0 && m_unk_A4 > 0) || m_unk_A8 == 2) {
        if (m_unk_A0 < 0)
            m_unk_A0 = 0;
        const int elapsed = m_unk_A8 == 1 ? m_unk_A0 : m_unk_A4 - m_unk_A0;
        const int alpha = elapsed * 255 / m_unk_A4;
        Application::GetInstance()->DrawRectangle(glitch::video::SColor(alpha, 0, 0, 0), glitch::core::recti(0, 0, g_ScreenW, g_ScreenH));
    }

    if (m_unk_148 > 0) {
        Application::GetInstance()->DrawRectangle(glitch::video::SColor(0xff, 0xff, 0xff, 0xff), glitch::core::recti(0, 0, g_ScreenW, g_ScreenH));
        m_unk_148 -= Application::GetInstance()->m_unk_74;
    } else if (m_unk_14C > 0) {
        m_unk_14C -= 10;
        Application::GetInstance()->DrawRectangle(glitch::video::SColor(m_unk_14C, 0xff, 0xff, 0xff), glitch::core::recti(0, 0, g_ScreenW, g_ScreenH));
    }

    Render2DInterface(GetCinematicAlpha());

    if (lineHeight > 0)
        Application::GetInstance()->DrawRectangle(glitch::video::SColor(0xff, 0, 0, 0), glitch::core::recti(0, g_ScreenH - lineHeight, g_ScreenW, g_ScreenH));

    m_fingerSlideTrace.Draw();
}
