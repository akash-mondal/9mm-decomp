#include "glitch/ps/PSConstants.h"

#include "game/GS_MainMenuLoading.h"

#include "game/Application.h"
#include "game/C9mmSceneManager.h"
#include "game/CGameObject.h"
#include "game/CGameSettings.h"
#include "game/CLevel.h"
#include "game/FlashManager.h"
#include "game/GS_FlashMainMenu.h"
#include "game/LoadingFX.h"
#include "game/VoxSoundManager.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/video/CNullDriver.h"

extern glitch::IDevice *g_device;
extern C9mmSceneManager *g_sceneManager;
extern int g_ScreenW;
extern int g_ScreenH;
extern bool g_00518c35;

float GetDeviceScaleFactor();
unsigned int GetCurrentGameResolution();
bool Is1024x768Res();

enum
{
    STATE_MAIN_MENU_LOADING = 7,

    STEP_LOAD_FLASH = 0,
    STEP_LOGO = 1,
    STEP_ORIENTATION = 2,
    STEP_CREATE_LEVEL = 3
};

static bool m_bWasInGLive;

static inline bool ToggleWasInGLive()
{
    bool wasInGLive = m_bWasInGLive;
    m_bWasInGLive = !m_bWasInGLive;
    return wasInGLive;
}

GS_MainMenuLoading::GS_MainMenuLoading(bool wasInGLive)
    : m_level(NULL)
    , m_unk_18(0)
    , m_unk_1C(0)
    , m_unk_24(false)
    , m_loadingFX(NULL)
{
    m_bWasInGLive = wasInGLive;
}

GS_MainMenuLoading::~GS_MainMenuLoading()
{
}

int GS_MainMenuLoading::Create()
{
    m_unk_1C = 0;
    m_unk_24 = false;
    FlashManager::GetInstance()->SetVisible(false);
    m_unk_18 = 0;
    return 1;
}

void GS_MainMenuLoading::Release()
{
    if (m_loadingFX) {
        m_loadingFX->Unload();
        RenderFX::ClearFonts(NULL);
        RenderFX::ClearGlyphTextureCaches(NULL);
        g_device->m_nullDriver->removeUnused();

        if (m_loadingFX) {
            delete m_loadingFX;
            m_loadingFX = NULL;
        }
    }
}

void GS_MainMenuLoading::Resume()
{
}

void GS_MainMenuLoading::Update()
{
    // left with break when the level is ready
    do {
        if (m_loadingFX && m_loadingFX->GetRoot())
            m_loadingFX->Update(Application::GetInstance()->m_unk_74, false);

        if (m_unk_1C == STEP_LOAD_FLASH) {
            const char *fileName = "mm_loading.swf";
            if (Is1024x768Res() && g_device->m_fileSystem->existFile("mm_loading_iPad.swf"))
                fileName = "mm_loading_iPad.swf";

            if (g_device->m_fileSystem->existFile("mm_loading_Mac_169.swf")) {
                unsigned int resolution = GetCurrentGameResolution();
                int width = resolution >> 16;
                int height = resolution & 0xffff;
                float aspect = static_cast<float>(width) / static_cast<float>(height);

                fileName = "mm_loading_Mac_169.swf";
                if (aspect == 4.0f / 3.0f && g_device->m_fileSystem->existFile("mm_loading_Mac_43.swf"))
                    fileName = "mm_loading_Mac_43.swf";
                if (aspect == 1.5f && g_device->m_fileSystem->existFile("mm_loading_Mac_32.swf"))
                    fileName = "mm_loading_Mac_32.swf";
                if (aspect == 1.25f && g_device->m_fileSystem->existFile("mm_loading_Mac_108.swf"))
                    fileName = "mm_loading_Mac_108.swf";
                if (aspect == 1.6f && g_device->m_fileSystem->existFile("mm_loading_Mac_85.swf"))
                    fileName = "mm_loading_Mac_85.swf";
            }

            m_loadingFX = new LoadingFX();
            RenderFX::InitializationParameters &parameters = m_loadingFX->m_initializationParameters;
            glitch::video::CNullDriver *driver = g_device->m_nullDriver;
            parameters.m_unk_20 = 1.0f;
            parameters.m_unk_1C = true;
            parameters.m_unk_18 = 0;
            parameters.m_unk_14 = 0;
            parameters.m_unk_10 = 0;
            parameters.m_unk_C = 0;
            parameters.m_unk_8 = 0;
            parameters.m_unk_4 = reinterpret_cast<glitch::video::ITexture *(*)(const char *, int &, int &)>(
                FlashManager::TextureLoaderCallback);
            parameters.m_unk_0 = reinterpret_cast<int>(driver);
            m_loadingFX->Load(fileName, 0);
        } else if (!GS_FlashMainMenu::s_showSplash && m_unk_1C == STEP_LOGO) {
            m_unk_1C = STEP_ORIENTATION;
            glitch::video::E_ORIENTATION orientation = CGameSettings::GetInstance()->m_unk_0;
            Application::GetInstance()->SetOrientation(orientation);
            FlashManager::GetInstance()->SetInternalState(0);
        } else if (m_unk_1C == STEP_LOGO) {
            Application::GetInstance()->InitFromLogo();
            if (Application::GetInstance()->m_unk_B4)
                Application::GetInstance()->Suspend();
        } else if (m_unk_1C == STEP_ORIENTATION) {
            glitch::video::E_ORIENTATION orientation = CGameSettings::GetInstance()->m_unk_0;
            Application::GetInstance()->SetOrientation(orientation);
            FlashManager::GetInstance()->SetInternalState(0);
        } else if (m_unk_1C == STEP_CREATE_LEVEL) {
            m_level = new CLevel(true);
            VoxSoundManager::GetInstance()->StopAllSounds(100);
            m_level->m_unk_84 = -1;
            g_00518c35 = false;
            g_sceneManager->setActiveCamera(static_cast<glitch::scene::ICameraSceneNode *>(g_sceneManager->addSceneNode("camera", 0)));
            m_unk_20 = m_level->InitLoading("main_menu.lvc");
        } else if (!m_level->LoadStep()) {
            if (m_unk_24)
                break;
            m_level->Init();
            m_level->GetPlayer()->Enable(false);
            m_unk_24 = true;
        }

        ++m_unk_1C;
        return;
    } while (false);

    bool showIntro = false;
    if (GS_FlashMainMenu::s_showSplash) {
        GS_FlashMainMenu::s_showIntro = true;
        GS_FlashMainMenu::s_showSplash = false;
        showIntro = true;
    }

    GS_FlashMainMenu *mainMenu = new GS_FlashMainMenu(showIntro);
    Application::GetInstance()->m_unk_99 = false;
    mainMenu->m_level = m_level;
    Application::GetInstance()->m_gxStateStack.ClearStateStack();
    FlashManager::GetInstance()->SetVisible(true);
    Application::GetInstance()->m_gxStateStack.PushState(mainMenu);

    if (ToggleWasInGLive() && FlashManager::GetInstance()->GetCurrentMenuName() == "CreateGameMenu")
        FlashManager::GetInstance()->PopToMenu("MainMenu", false);
}

void GS_MainMenuLoading::Render()
{
    if (!m_loadingFX || !m_loadingFX->GetRoot())
        return;

    float height = static_cast<float>(g_ScreenH);
    float heightScale = GetDeviceScaleFactor();
    float width = static_cast<float>(g_ScreenW);
    float widthScale = GetDeviceScaleFactor();
    m_loadingFX->SetViewport(0, 0, static_cast<int>(width * widthScale), static_cast<int>(height * heightScale));
    m_loadingFX->Render();
}

void GS_MainMenuLoading::onEvent(const IEvent *, const EventManager *)
{
}

bool GS_MainMenuLoading::isKindOf(int kind)
{
    return kind == STATE_MAIN_MENU_LOADING;
}
