#include "game/Application.h"
#include "functions.h"
#include "globals.h"

void Application::SetOrientation(glitch::video::E_ORIENTATION value)
{
}

void Application::UnloadLevelStrings()
{
    if (m_unk_4C) {
        m_unk_4C->FreeMemory();
    }
}
