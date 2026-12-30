#include "game/GS_Test.h"
#include "game/CLevel.h"
#include "glitch/IDevice.h"
#include "glitch/video/CNullDriver.h"

extern glitch::IDevice **g_00514658;

GS_Test::~GS_Test()
{
}

bool GS_Test::isKindOf(int kind)
{
    return kind == 1;
}

void GS_Test::Release()
{
    if (m_level != NULL) {
        delete m_level;
        m_level = NULL;
    }
    (*g_00514658)->m_nullDriver->removeUnused();
}

void GS_Test::Render()
{
    m_level->Render();
    glitch::video::CNullDriver *driver = (*g_00514658)->m_nullDriver;
    driver->beginScene2D();
    driver->endScene2D();
}

void GS_Test::Pause()
{
}

void GS_Test::Resume()
{
    m_unk_1C = false;
}
