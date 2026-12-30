#include "game/FlashManager.h"
#include "game/Application.h"
#include "game/MyMenuFX.h"
#include "gameswf/character.h"
#include "gameswf/root.h"
#include "glitch/IDevice.h"
#include "glitch/video/ITexture.h"
#include <stdio.h>
#include <string.h>

extern int g_ScreenW;
extern int g_ScreenH;

struct DeviceEx : glitch::IDevice {
    char pad_24[0x10];
    void* m_fileSystem; // +0x34
};

extern DeviceEx* g_device;

namespace glitch {
inline void intrusive_ptr_release(const IReferenceCounted* p)
{
    p->drop();
}
namespace video {
struct CTextureManager {
    boost::intrusive_ptr<ITexture> getTexture(const char* name, const char* group);
};
}
}

struct NullDriverEx {
    void** vtable;
    char pad_4[0x5C];
    unsigned int m_textureCreationFlags; // +0x60
    char pad_64[0x54];
    glitch::video::CTextureManager* m_textureManager; // +0xB8
};

void FlashManager::LoadSwf(const char* name)
{
    char path[64];
    sprintf(path, "%s_Mac.swf", name);

    void* fileSystem = g_device->m_fileSystem;
    typedef bool (*ExistFileFn)(void*, const char*);
    ExistFileFn existFile = (*reinterpret_cast<ExistFileFn**>(fileSystem))[0x44 / 4];

    if (!existFile(fileSystem, path)) {
        sprintf(path, "%s_Mac.swf", name);
        fileSystem = g_device->m_fileSystem;
        existFile = (*reinterpret_cast<ExistFileFn**>(fileSystem))[0x44 / 4];
        if (!existFile(fileSystem, path)) {
            return;
        }
    }

    m_myMenuFX->Load(path, 0);

    if (m_myMenuFX->GetRoot() == 0) {
        m_unk_B4 = 1.0f;
        m_unk_B8 = 1.0f;
    } else {
        m_unk_B4 = static_cast<float>(m_myMenuFX->GetRoot()->get_movie_width()) / static_cast<float>(g_ScreenW);
        m_unk_B8 = static_cast<float>(m_myMenuFX->GetRoot()->get_movie_height()) / static_cast<float>(g_ScreenH);
    }

    gameswf::array<gameswf::character*>* widgets = reinterpret_cast<gameswf::array<gameswf::character*>*>(
        m_myMenuFX->FindCharacters(m_myMenuFX->GetFlashRoot(), "widget", 0));
    gameswf::character** items = reinterpret_cast<gameswf::character**>(const_cast<char*>(widgets->m_unk_0));
    for (int i = 0; i < widgets->m_unk_4; ++i) {
        items[i]->m_unk_9B = false;
    }
}

int FlashManager::TextureLoaderCallback(const char* filename, int& width, int& height)
{
    if (strcmp(filename, "loading_bg.tga") == 0) {
        return TextureLoaderCallback(s_loadingTexture, width, height);
    }

    NullDriverEx* driver = reinterpret_cast<NullDriverEx*>(g_device->m_nullDriver);
    typedef void (*SetFlagFn)(void*, int, bool);
    SetFlagFn setFlag = reinterpret_cast<SetFlagFn>(driver->vtable[0x80 / 4]);
    bool prevMipmaps = ((driver->m_textureCreationFlags >> 4) & 1) != 0;
    setFlag(driver, 0x10, true);

    std::basic_string<char, std::char_traits<char>, glitch::core::SAllocator<char, static_cast<glitch::memory::E_MEMORY_HINT>(0)> > name(filename);
    name.resize(name.find('.', 0), 0);

    char path[64];
    sprintf(path, "./textures/%s.tga", name.c_str());

    boost::intrusive_ptr<glitch::video::ITexture> tex = driver->m_textureManager->getTexture(path, 0);
    glitch::video::ITexture* result = tex.get();
    if (result) {
        result->drop();
        width = result->m_unk_C.Width;
        height = result->m_unk_C.Height;
    }

    driver = reinterpret_cast<NullDriverEx*>(g_device->m_nullDriver);
    setFlag = reinterpret_cast<SetFlagFn>(driver->vtable[0x80 / 4]);
    setFlag(driver, 0x10, prevMipmaps);
    return reinterpret_cast<int>(result);
}

void FlashManager::UpdateMouseWithGamepad(float dt)
{
    int sampleTime = 600;
    float smoothFactor = 0.1f;
    if (m_unk_224 == 0.0f) {
        sampleTime = 100;
        smoothFactor = 1.0f;
    }
    int time = Application::GetInstance()->m_unk_70;
    float deltaX = dt * m_unk_22C.smooth(m_unk_224, time, smoothFactor, sampleTime)->m_value;

    int sampleTimeY = 600;
    float smoothFactorY = 0.1f;
    if (m_unk_228 == 0.0f) {
        sampleTimeY = 100;
        smoothFactorY = 1.0f;
    }
    int timeY = Application::GetInstance()->m_unk_70;
    float deltaY = dt * m_unk_258.smooth(m_unk_228, timeY, smoothFactorY, sampleTimeY)->m_value;

    Application* appX = Application::GetInstance();
    float maxX = static_cast<float>(g_ScreenW);
    float minX = 0.0f;
    float curX = static_cast<float>(*reinterpret_cast<int*>(&Application::GetInstance()->m_iguiElement)) + deltaX;
    float clampedX = curX < minX ? minX : curX;
    if (clampedX >= maxX) {
        clampedX = maxX;
    }
    *reinterpret_cast<int*>(&appX->m_iguiElement) = static_cast<int>(clampedX);

    Application* appY = Application::GetInstance();
    float maxY = static_cast<float>(g_ScreenH);
    float minY = 0.0f;
    float curY = static_cast<float>(*reinterpret_cast<int*>(&Application::GetInstance()->m_cguiModalScreen)) + deltaY;
    float clampedY = curY < minY ? minY : curY;
    if (clampedY >= maxY) {
        clampedY = maxY;
    }
    *reinterpret_cast<int*>(&appY->m_cguiModalScreen) = static_cast<int>(clampedY);
}
