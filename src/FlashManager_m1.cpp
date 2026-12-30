#include "game/FlashManager.h"
#include "game/Application.h"
#include "game/CGameSettings.h"
#include "game/FlashEventManager.h"
#include "game/FlashJoystick.h"
#include "game/GlobalEventManager.h"
#include "game/MyMenuFX.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/root.h"
#include "glitch/IDevice.h"
#include "glitch/core/position2d.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "Menus/HudState.h"
#include <stdio.h>
#include <string.h>

extern int g_ScreenW;
extern int g_ScreenH;
extern glitch::IDevice **g_00514658;
extern CGameSettings **g_00514664;

extern void fn_00443bc4(int, char *, ...);

void FlashManager::LoadSwf(const char *name)
{
    char path[64];
    sprintf(path, "%s_Mac.swf", name);

    if (!(*g_00514658)->m_fileSystem->existFile(path)) {
        sprintf(path, "%s_Mac.swf", name);
        if (!(*g_00514658)->m_fileSystem->existFile(path)) {
            return;
        }
    }

    m_myMenuFX->Load(path, 0);

    if (m_myMenuFX->GetRoot()) {
        m_unk_B4 = static_cast<float>(m_myMenuFX->GetRoot()->get_movie_width()) /
                   static_cast<float>(g_ScreenW);
        m_unk_B8 = static_cast<float>(m_myMenuFX->GetRoot()->get_movie_height()) /
                   static_cast<float>(g_ScreenH);
    } else {
        m_unk_B4 = 1.0f;
        m_unk_B8 = 1.0f;
    }

    gameswf::array<gameswf::character *> *widgets =
        m_myMenuFX->FindCharacters(m_myMenuFX->GetFlashRoot(), "widget", 0);
    for (int i = 0; i < widgets->m_unk_4; ++i) {
        widgets->m_unk_0[i]->m_unk_9B = false;
    }
}

void FlashManager::SetInternalState(int state)
{
    if (m_unk_BC != state) {
        Application::GetInstance()->m_unk_99 = true;

        if (static_cast<unsigned int>(m_unk_BC) <= 1) {
            m_evManager->RemoveAllObjects();
            m_evManager->ClearAllEvents();
            DestroyWidgets();
            DestroyStates();
            m_myMenuFX->Unload();
            RenderFX::ClearFonts(0);
            RenderFX::ClearGlyphTextureCaches(0);
            (*g_00514658)->m_nullDriver->IVideoDriver::removeUnused();
        }

        m_unk_BC = state;

        if (state != 0) {
            if (state != 1) {
                if (state != 2) {
                    fn_00443bc4(0xc, "try to switch Flash Manager to unknown internal state");
                }
            } else {
                LoadSwf("HUD");
                m_myMenuFX->SetInputBehavior(4);
                CreateWidgets();
                CreateStates();
                RenderFX::ForceTexturesToVRAM(true, 0);
                m_evManager->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_0);

                FlashCharacter target("Target_IG", false);
                m_unk_80 = target;
                FlashCharacter cursor("Cursor_IG", false);
                m_unk_30 = cursor;

                if (m_unk_21C) {
                    delete m_unk_21C;
                    m_unk_21C = 0;
                }
                m_unk_21C = new FlashCharacter("Widget_textbox", false);
                m_unk_21C->SetVisible(false);
            }
        } else {
            LoadSwf("MainMenu");
            m_myMenuFX->SetInputBehavior(4);
            CreateWidgets();
            CreateStates();
            RenderFX::ForceTexturesToVRAM(true, 0);
            m_evManager->SetMenuBehavior(FlashEventManager::MENU_BEHAVIOR_1);

            FlashCharacter cursor("Cursor_MM", false);
            m_unk_8 = cursor;
            FlashCharacter target("Target_MM", false);
            m_unk_58 = target;
            m_unk_8.SetVisible(false);

            if (m_unk_21C) {
                delete m_unk_21C;
                m_unk_21C = 0;
            }
            m_unk_21C = new FlashCharacter("Widget_textbox", false);
            m_unk_21C->SetVisible(false);
        }
    }
}

int FlashManager::TextureLoaderCallback(const char *filename, int &width, int &height)
{
    if (strcmp(filename, "loading_bg.tga") == 0) {
        return TextureLoaderCallback(s_loadingTexture.c_str(), width, height);
    }

    glitch::video::CNullDriver *driver = (*g_00514658)->m_nullDriver;
    bool previousOption = ((driver->m_unk_60 >> 4) & 1) != 0;
    driver->setOption(0x10, true);

    glitch::core::stringc name(filename);
    name.resize(name.find('.', 0), 0);

    char path[64];
    sprintf(path, "./textures/%s.tga", name.c_str());

    glitch::video::ITexture *texture = driver->m_textureManager->getTexture(path, 0).get();
    if (texture) {
        width = texture->m_unk_C.Width;
        height = texture->m_unk_C.Height;
    }

    (*g_00514658)->m_nullDriver->setOption(0x10, previousOption);
    return reinterpret_cast<int>(texture);
}

void FlashManager::UpdateMouseWithGamepad(float deltaTime)
{
    int sampleTimeX = 600;
    float smoothFactorX = 0.1f;
    if (m_unk_224 == 0.0f) {
        sampleTimeX = 100;
        smoothFactorX = 1.0f;
    }
    int timeX = Application::GetInstance()->m_unk_70;
    float deltaX = deltaTime * m_unk_22C.smooth(m_unk_224, timeX, smoothFactorX, sampleTimeX)->m_value;

    int sampleTimeY = 600;
    float smoothFactorY = 0.1f;
    if (m_unk_228 == 0.0f) {
        sampleTimeY = 100;
        smoothFactorY = 1.0f;
    }
    int timeY = Application::GetInstance()->m_unk_70;
    float deltaY = deltaTime * m_unk_258.smooth(m_unk_228, timeY, smoothFactorY, sampleTimeY)->m_value;

    Application *applicationX = Application::GetInstance();
    float maxX = static_cast<float>(g_ScreenW);
    float minX = 0.0f;
    float currentX = static_cast<float>(Application::GetInstance()->m_iguiElement) + deltaX;
    float clampedX = currentX < minX ? minX : currentX;
    if (!(clampedX < maxX)) {
        clampedX = maxX;
    }
    applicationX->m_iguiElement = static_cast<int>(clampedX);

    Application *applicationY = Application::GetInstance();
    float maxY = static_cast<float>(g_ScreenH);
    float minY = 0.0f;
    float currentY = static_cast<float>(Application::GetInstance()->m_cguiModalScreen) + deltaY;
    float clampedY = currentY < minY ? minY : currentY;
    if (!(clampedY < maxY)) {
        clampedY = maxY;
    }
    applicationY->m_cguiModalScreen = static_cast<int>(clampedY);
}

void FlashManager::SetJoystickPosition(bool useConfiguredPosition)
{
    FlashEventableObject *button =
        static_cast<Menus::HudState *>(m_myMenuFX->GetState("Hud"))->GetButton(0);
    FlashJoystick *joystick = static_cast<FlashJoystick *>(button);

    int horizontal;
    int vertical;

    if (useConfiguredPosition) {
        if (!CGameSettings::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
                   "../../src/GameSettings.h");
        }

        if (CGameSettings::Singleton->m_unk_50) {
            horizontal = g_ScreenW - button->GetPos().X;
            vertical = button->GetPos().Y;
        } else {
            horizontal = button->GetPos().X;
            vertical = button->GetPos().Y;
        }
    } else {
        horizontal = g_ScreenW - button->GetPos().X;
        vertical = button->GetPos().Y;
    }

    joystick->SetPosition(horizontal, vertical, true);

    if (!CGameSettings::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x35,
               "../../src/GameSettings.h");
    }

    int leftBorder = 0;
    if (CGameSettings::Singleton->m_unk_50) {
        leftBorder = g_ScreenW;
    }
    joystick->SetLeftBoarder(leftBorder);
}

void FlashManager::Init()
{
    if (m_myMenuFX) {
        printf("assert %s failed(%d) %s\n", "!m_menuFX", 0x111,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/FlashManager.cpp");
    }

    RenderFX::InitializationParameters parameters = {};
    parameters.m_unk_0 = reinterpret_cast<int>((*g_00514658)->m_nullDriver);
    parameters.m_unk_4 = reinterpret_cast<glitch::video::ITexture *(*)(const char *, int &, int &)>(
        TextureLoaderCallback);
    parameters.m_unk_8 = 0;
    parameters.m_unk_C = 0x400;
    parameters.m_unk_10 = 0x400;
    parameters.m_unk_14 = 0;
    parameters.m_unk_18 = 0;
    parameters.m_unk_1C = true;
    parameters.m_unk_20 = 1.0f;

    if (Application::GetInstance()->m_unk_88 != 5 &&
        Application::GetInstance()->m_unk_88 != 6 &&
        Application::GetInstance()->m_unk_88 != 7) {
        parameters.m_unk_C = 0x200;
    } else {
        parameters.m_unk_C = 0x400;
    }

    RenderFX::Initialize(parameters);

    m_evManager = new FlashEventManager();
    m_myMenuFX = new MyMenuFX();
    SetInternalState(2);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(5, this);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(6, this);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(1, this);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(0, this);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->attach(4, this);
}
