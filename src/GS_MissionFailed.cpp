#include "game/GS_MissionFailed.h"
#include "game/Application.h"
#include "game/FlashCharacter.h"
#include "glitch/IDevice.h"
#include "glitch/core/rect.h"
#include "glitch/video/CNullDriver.h"

extern "C" unsigned int CGMainDisplayID(void);
extern "C" int CGDisplayHideCursor(unsigned int display);

extern glitch::IDevice **g_00514658;
extern int *g_005146a8;
extern int *g_005146c8;

GS_MissionFailed::GS_MissionFailed()
    : m_unk_28(4000.0f)
    , m_unk_30(0)
    , m_unk_34(false)
    , m_unk_35(false)
    , m_unk_38(0)
{
    m_flashCharacter = new FlashCharacter("txt_fail", false);

    m_unk_20.Red = 0;
    m_unk_20.Green = 0;
    m_unk_20.Blue = 0;
    m_unk_20.Alpha = 0xC0;
    m_unk_1C.Red = 0;
    m_unk_1C.Green = 0;
    m_unk_1C.Blue = 0;
    m_unk_1C.Alpha = 0;
}

GS_MissionFailed::~GS_MissionFailed()
{
    CGDisplayHideCursor(CGMainDisplayID());

    delete m_flashCharacter;
    m_flashCharacter = NULL;
}

bool GS_MissionFailed::isKindOf(int kind)
{
    return kind == 0x23;
}

void GS_MissionFailed::Resume()
{
}

void GS_MissionFailed::Render()
{
    if (GetParent(0)) {
        GetParent(0)->Render();
    }

    glitch::video::CNullDriver *driver = (*g_00514658)->m_nullDriver;
    driver->beginScene2D();

    glitch::core::recti rect;
    rect.m_unk_0 = 0;
    rect.m_unk_4 = 0;
    rect.m_unk_8 = *g_005146c8;
    rect.m_unk_C = *g_005146a8;

    glitch::video::SColor color = m_unk_1C.getInterpolated(
        m_unk_20, m_unk_28 / 4000.0f);
    Application::GetInstance()->DrawRectangle(color, rect);

    driver->endScene2D();
}
