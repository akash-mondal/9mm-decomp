#include "game/GS_FlashMainMenu.h"
#include "game/CLevel.h"
#include "game/FlashManager.h"
#include "glitch/IDevice.h"
#include "glitch/video/CMaterialRendererManager.h"
#include "glitch/video/CNullDriver.h"

extern glitch::IDevice **g_00514658;
extern bool *g_005146d8;
extern char vt_00529868[];
extern char vt_0052989c[];

GS_FlashMainMenu::GS_FlashMainMenu(bool showIntro)
    : m_level(NULL), m_unk_1C(true), m_unk_1D(showIntro)
{
    reinterpret_cast<void **>(this)[0] = vt_00529868;
    reinterpret_cast<void **>(static_cast<IEventRecv *>(this))[0] = vt_0052989c;
}

void GS_FlashMainMenu::Resume()
{
}

__attribute__((noinline, weak)) void GS_FlashMainMenu::onEvent(const IEvent *, const EventManager *)
{
}

void GS_FlashMainMenu::StopUpdateAndRender()
{
    m_unk_1C = false;
}

void GS_FlashMainMenu::StartUpdateAndRender()
{
    m_unk_1C = true;
}

void GS_FlashMainMenu::Render()
{
    if (m_level != NULL && m_unk_1C) {
        typedef void (CLevel::*LevelRender)();
        typedef void (GS_FlashMainMenu::*RenderTailCall)();
        LevelRender levelRender = &CLevel::Render;
        RenderTailCall render = reinterpret_cast<RenderTailCall>(levelRender);
        __attribute__((musttail)) return
            (reinterpret_cast<GS_FlashMainMenu *>(m_level)->*render)();
    }
}

GS_FlashMainMenu::~GS_FlashMainMenu()
{
    reinterpret_cast<void **>(this)[0] = vt_00529868;
    reinterpret_cast<void **>(static_cast<IEventRecv *>(this))[0] = vt_0052989c;
    glitch::video::IVideoDriver *driver = (*g_00514658)->m_nullDriver;
    boost::intrusive_ptr<glitch::video::CMaterial> material =
        driver->m_unk_B4->getMaterialInstance(static_cast<glitch::video::E_MATERIAL_TYPE>(0), true);
    driver->setMaterial(
        material,
        static_cast<const boost::intrusive_ptr<glitch::video::CVertexAttributeMap> *>(0));
    driver->removeUnused();
}

void GS_FlashMainMenu::Release()
{
    if (m_level != NULL) {
        delete m_level;
        m_level = NULL;
    }
    FlashManager::GetInstance()->SetInternalState(2);
}

void GS_FlashMainMenu::Update()
{
    if (m_level != NULL && m_unk_1C) {
        m_level->Update();
    }

    if (*g_005146d8) {
        std::string debugText = FlashManager::GetInstance()->m_unk_AC;
        debugText += "\n";
        debugText += FlashManager::GetInstance()->m_unk_B0;
        m_flashCharacter.SetText(debugText.c_str(), true);
    }
}

bool GS_FlashMainMenu::isKindOf(int kind)
{
    return kind == 3;
}
