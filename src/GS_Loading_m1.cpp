#include "game/GS_Loading.h"
#include "game/GlobalEventManager.h"
#include "game/LoadingFX.h"
#include "glitch/IDevice.h"
#include "glitch/video/CNullDriver.h"
#include <stdio.h>

extern glitch::IDevice **g_00514658;
extern char vt_0051d968[];
extern char vt_0051d99c[];

GS_Loading::~GS_Loading()
{
    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(5, this);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(0, this);

    if (!GlobalEventManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
               "../../src/Gameplay/Core/EventsManager/EventManager.h");
    }
    GlobalEventManager::Singleton->detach(4, this);

    if (m_loadingFX) {
        m_loadingFX->Unload();
        RenderFX::ClearFonts(0);
        RenderFX::ClearGlyphTextureCaches(0);
        (*g_00514658)->m_nullDriver->removeUnused();
        if (m_loadingFX) {
            delete m_loadingFX;
            m_loadingFX = 0;
        }
    }
}

GS_Loading::GS_Loading()
    : m_unk_18("")
    , m_unk_1C(-1)
    , m_unk_20("")
    , m_unk_24(-1)
    , m_loadingFX(0)
    , m_unk_34("txt")
    , m_unk_38("txt_title")
    , m_unk_3C("txt_situation")
    , m_unk_40("txt_objective")
    , m_gs_Test(0)
    , m_unk_48(0)
    , m_unk_4C(0)
    , m_unk_50(-1)
    , m_unk_54(0)
    , m_unk_58(false)
    , m_unk_59(false)
{
    *reinterpret_cast<void **>(this) = vt_0051d968;
    *reinterpret_cast<void **>(static_cast<IEventRecv *>(this)) = vt_0051d99c;
}
