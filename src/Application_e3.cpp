#include "game/Application.h"
#include "glitch/IDevice.h"
#include "glitch/os/Printer.h"
#include "functions.h"
#include "globals.h"
#include "game/VoxSoundManager.h"
#include "glitch/core/vector3d.h"

void Application::InitWin32(glitch::IDevice *device)
{
    glitch::os::Printer::setLogLevel(static_cast<glitch::ELOG_LEVEL>(3));
    Init(device);
}

void Application::StopTitleMusic(int value)
{
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Stop("m_title", 2000);
}

void Application::PlayTitleMusic()
{
    glitch::core::vector3d<float> a_vector3d;
    VoxSoundManager **voxSoundManager = static_cast<VoxSoundManager **>(&VoxSoundManager::Singleton);
    if (!VoxSoundManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    VoxSoundManager *voxSoundManager2 = *voxSoundManager;
    if (voxSoundManager2->IsPlaying("m_title")) {
        return;
    }
    a_vector3d.X = 0.0f;
    a_vector3d.Y = 0.0f;
    a_vector3d.Z = 0.0f;
    if (!*voxSoundManager) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x3d, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/IO/Audio/VoxSoundManager.h");
    }
    (*voxSoundManager)->Play("m_title", a_vector3d, 0, 0);
}
