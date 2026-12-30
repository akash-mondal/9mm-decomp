#include "game/GS_MainMenuLoading.h"
#include "glitch/IDevice.h"
#include "glitch/video/IVideoDriver.h"

extern float GetDeviceScaleFactor();
extern int g_ScreenH;
extern int g_ScreenW;
extern glitch::IDevice *g_device;

extern "C" void __cxa_pure_virtual()
{
}

struct FlashManager {
    static FlashManager *GetInstance();
    void SetVisible(bool);
};

struct RenderFX {
    virtual ~RenderFX();
    virtual int Load(const char *, gameswf::player_context *);
    virtual void Unload();
    static void ClearGlyphTextureCaches(gameswf::player_context *);
    void *GetRoot() const;
    static void ClearFonts(gameswf::player_context *);
    void SetViewport(int, int, int, int);
    void Render();
};

struct LoadingFX : RenderFX {
    virtual ~LoadingFX();
};

namespace glitch { namespace video {
struct CNullDriver : IVideoDriver {
    virtual ~CNullDriver();
};
}}

static bool m_bWasInGLive;

bool GS_MainMenuLoading::isKindOf(int kind)
{
    return kind == 7;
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

void GS_MainMenuLoading::Release()
{
    if (m_loadingFX) {
        m_loadingFX->Unload();
        RenderFX::ClearFonts(0);
        RenderFX::ClearGlyphTextureCaches(0);
        g_device->m_nullDriver->removeUnused();

        if (m_loadingFX) {
            delete m_loadingFX;
            m_loadingFX = NULL;
        }
    }
}

bool GS_MainMenuLoading::Create()
{
    m_unk_1C = 0;
    m_unk_24 = false;
    FlashManager::GetInstance()->SetVisible(false);
    m_unk_18 = 0;
    return true;
}

void GS_MainMenuLoading::Render()
{
    if (!m_loadingFX || !m_loadingFX->GetRoot()) {
        return;
    }

    float height = static_cast<float>(g_ScreenH);
    float heightScale = GetDeviceScaleFactor();
    float width = static_cast<float>(g_ScreenW);
    float widthScale = GetDeviceScaleFactor();
    m_loadingFX->SetViewport(0, 0,
        static_cast<int>(width * widthScale),
        static_cast<int>(height * heightScale));
    m_loadingFX->Render();
}

void GS_MainMenuLoading::onEvent(const IEvent *, const EventManager *)
{
}

void GS_MainMenuLoading::Resume()
{
}
