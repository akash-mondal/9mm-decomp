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

struct ViewportInfoLike
{
    char pad_0[0xc];
    int width;
    int height;
};

struct VideoDriverHolderLike
{
    char pad_0[0xa4];
    ViewportInfoLike **viewportPtr;
};

struct FileSystemPVSLike
{
    void *vtable;
};

struct DevicePVSLike
{
    char pad_0[0x10];
    VideoDriverHolderLike *videoDriver;
    char pad_14[0x20];
    FileSystemPVSLike *fileSystem;
};

extern DevicePVSLike *g_device;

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

void CLevel::Render2D()
{
    float flashA = *reinterpret_cast<float *>(&m_unk_12C[12]);
    if (flashA > 0.0f)
    {
        glitch::core::recti full = {0, 0, g_ScreenW, g_ScreenH};
        glitch::video::SColor col;
        col.Alpha = static_cast<unsigned char>(static_cast<int>(flashA * 255.0f));
        col.Blue = static_cast<unsigned char>(static_cast<int>(*reinterpret_cast<float *>(&m_unk_12C[11]) * 255.0f));
        col.Green = static_cast<unsigned char>(static_cast<int>(*reinterpret_cast<float *>(&m_unk_12C[10]) * 255.0f));
        col.Red = static_cast<unsigned char>(static_cast<int>(*reinterpret_cast<float *>(&m_unk_12C[9]) * 255.0f));
        Application::GetInstance()->DrawRectangle(col, full);
    }

    if (!Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(1) &&
        !Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(0x11))
        return;

    int lineH = GetCinematicLineHeight();
    if (lineH > 0)
    {
        glitch::core::recti topBar = {0, 0, g_ScreenW, lineH};
        glitch::video::SColor black = makeSColor(0xff000000u);
        Application::GetInstance()->DrawRectangle(black, topBar);
    }

    int fadeCur = m_unk_A0;
    if ((fadeCur >= 1 && m_unk_A4 > 0) || m_unk_A8 == 2)
    {
        if (fadeCur < 0)
        {
            fadeCur = 0;
            m_unk_A0 = 0;
        }
        if (m_unk_A8 != 1)
            fadeCur = m_unk_A4 - fadeCur;
        glitch::core::recti full = {0, 0, g_ScreenW, g_ScreenH};
        glitch::video::SColor col = makeSColor(static_cast<unsigned int>((fadeCur * 255) / m_unk_A4) << 24);
        Application::GetInstance()->DrawRectangle(col, full);
    }

    if (m_unk_12C[7] >= 1)
    {
        glitch::core::recti full = {0, 0, g_ScreenW, g_ScreenH};
        glitch::video::SColor white = makeSColor(0xffffffffu);
        Application::GetInstance()->DrawRectangle(white, full);
        m_unk_12C[7] -= Application::GetInstance()->m_unk_74;
    }
    else if (m_unk_12C[8] >= 1)
    {
        m_unk_12C[8] -= 10;
        glitch::core::recti full = {0, 0, g_ScreenW, g_ScreenH};
        glitch::video::SColor col = makeSColor((static_cast<unsigned int>(m_unk_12C[8]) << 24) | 0x00ffffffu);
        Application::GetInstance()->DrawRectangle(col, full);
    }

    Render2DInterface(GetCinematicAlpha());

    if (lineH >= 1)
    {
        glitch::core::recti botBar = {0, g_ScreenH - lineH, g_ScreenW, g_ScreenH};
        glitch::video::SColor black = makeSColor(0xff000000u);
        Application::GetInstance()->DrawRectangle(black, botBar);
    }

    m_fingerSlideTrace.Draw();
}

bool CLevel::GetScreenCoordinatesFrom3DPosition(const glitch::core::vector3df &pos, int &outX, int &outY)
{
    outX = -1;
    outY = -1;

    void *cam = reinterpret_cast<SceneMgrCamLike *>(g_sceneManager)->activeCam;
    if (!cam)
        return false;

    ViewportInfoLike *vp = *(g_device->videoDriver->viewportPtr - 1);
    int w = vp->width;
    int h = vp->height;

    typedef const glitch::core::matrix4 &(*GetMatFn)(void *);
    const glitch::core::matrix4 &proj = (*reinterpret_cast<GetMatFn **>(cam))[0xf8 / 4](cam);
    glitch::core::matrix4 trans(proj, glitch::core::matrix4::E_CONSTRUCTOR_1);
    const glitch::core::matrix4 &view = (*reinterpret_cast<GetMatFn **>(cam))[0xfc / 4](cam);
    trans = trans * view;

    float v[4] = {pos.X, pos.Y, pos.Z, 1.0f};
    trans.multiplyWith1x4Matrix(v);

    if (v[3] < 0.0f)
        return false;

    float zDiv = 1.0f;
    if (v[3] != 0.0f)
        zDiv = 0.5f / v[3];

    int halfW = static_cast<int>(static_cast<float>(w) * 0.5f);
    int halfH = static_cast<int>(static_cast<float>(h) * 0.5f);
    outX = halfW + static_cast<int>(floorf(static_cast<float>(halfW) * v[0] * zDiv + 0.5f));
    outY = halfH - static_cast<int>(floorf(static_cast<float>(halfH) * (v[1] * zDiv) + 0.5f));

    outX = static_cast<int>(static_cast<float>(outX) / GetDeviceScaleFactor());
    outY = static_cast<int>(static_cast<float>(outY) / GetDeviceScaleFactor());
    return true;
}

bool CLevel::Load(CMemoryStream *stream)
{
    int levelId = 0;
    stream->Read(levelId);
    stream->Read(reinterpret_cast<unsigned char &>(CLevel::s_bHideInterface));

    unsigned char a, r, g, b;
    stream->Read(a);
    stream->Read(r);
    stream->Read(g);
    stream->Read(b);
    glitch::video::SColor fogColor;
    fogColor.Alpha = a;
    fogColor.Red = r;
    fogColor.Green = g;
    fogColor.Blue = b;
    SetFogColor(fogColor);

    float fogNear = 0.0f;
    float fogFar = 0.0f;
    stream->Read(fogNear);
    stream->Read(fogFar);
    SetFogDistance(fogNear, fogFar);

    if (m_unk_30 == 0)
        m_unk_30 = levelId;

    stream->Read(m_unk_5C);
    int desc = 0;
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

    for (int i = 0; i < savedCount; ++i)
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

bool CLevel::Save(CMemoryStream *stream)
{
    stream->Write(m_unk_30);
    stream->Write(static_cast<unsigned char>(CLevel::s_bHideInterface));

    unsigned char *fogBytes = reinterpret_cast<unsigned char *>(&m_fogColor);
    stream->Write(fogBytes[3]);
    stream->Write(fogBytes[0]);
    stream->Write(fogBytes[1]);
    stream->Write(fogBytes[2]);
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

    getHud()->ShowCheckpoint();
    return true;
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

void CLevel::LoadPVS()
{
    FileSystemPVSLike *fs = g_device->fileSystem;
    typedef glitch::core::stringc (*GetBaseNameFn)(FileSystemPVSLike *, const glitch::core::stringc &, bool);
    typedef void *(*OpenFileFn)(FileSystemPVSLike *, const char *);
    typedef void (*ReadFn)(void *, void *, unsigned int);
    typedef void (*DropFn)(void *);

    glitch::core::stringc pvsPath = (*reinterpret_cast<GetBaseNameFn **>(fs))[0x3c / 4](fs, m_unk_6C, false);
    pvsPath.append(".pvs");
    void *file = (*reinterpret_cast<OpenFileFn **>(fs))[0x0c / 4](fs, pvsPath.c_str());
    if (!file)
    {
        m_unk_320 = false;
        return;
    }

    m_unk_320 = true;
    ReadFn readFn = (*reinterpret_cast<ReadFn **>(file))[0x10 / 4];

    glitch::core::vector3df v0 = {0.0f, 0.0f, 0.0f};
    glitch::core::vector3df v1 = {0.0f, 0.0f, 0.0f};
    glitch::core::vector3df v2 = {0.0f, 0.0f, 0.0f};
    glitch::core::vector3df v3 = {0.0f, 0.0f, 0.0f};
    unsigned int countX = 0, countY = 0, countZ = 0;

    readFn(file, &v0, sizeof(v0));
    readFn(file, &v1, sizeof(v1));
    readFn(file, &v2, sizeof(v2));
    readFn(file, &v3, sizeof(v3));
    readFn(file, &countX, sizeof(countX));
    readFn(file, &countY, sizeof(countY));
    readFn(file, &countZ, sizeof(countZ));

    CPVSCellSpace space(v0, v1, v2, v3, countX, countY, countZ);
    m_cpvsCellSpace = space;

    unsigned int mapCount = 0;
    readFn(file, &mapCount, sizeof(mapCount));
    m_unk_300.clear();
    for (unsigned int i = 0; i < mapCount; ++i)
    {
        unsigned long long key = 0;
        unsigned int val = 0;
        readFn(file, &key, sizeof(key));
        readFn(file, &val, sizeof(val));
        m_unk_300[key] = val;
    }

    unsigned int arrCount = 0;
    readFn(file, &arrCount, sizeof(arrCount));
    m_unk_2F4.resize(arrCount);
    for (unsigned int i = 0; i < arrCount; ++i)
        readFn(file, &m_unk_2F4[i], sizeof(unsigned int));

    if (m_unk_300.size() >= 32)
    {
        m_unk_2DC.resize(arrCount);
        for (unsigned int i = 0; i < arrCount; ++i)
            readFn(file, &m_unk_2DC[i], sizeof(unsigned long long));
    }
    else
    {
        m_unk_2E8.resize(arrCount);
        for (unsigned int i = 0; i < arrCount; ++i)
            readFn(file, &m_unk_2E8[i], sizeof(unsigned int));
    }

    (*reinterpret_cast<DropFn **>(file))[0x08 / 4](file);
    m_unk_318 = 0xffffffffu;
    m_unk_31C = -1;
}
