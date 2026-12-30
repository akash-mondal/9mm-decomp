#include "game/GS_Test.h"
#include "game/CLevel.h"
#include "glitch/IDevice.h"
#include "glitch/video/CNullDriver.h"
#include "functions.h"
#include "globals.h"

extern glitch::IDevice *g_device;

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
    g_device->m_nullDriver->removeUnused();
}

void GS_Test::Render()
{
    glitch::video::CNullDriver *driver = g_device->m_nullDriver;
    m_level->Render();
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

GS_Test::GS_Test()
{
    m_unk_1C = 0;
}
