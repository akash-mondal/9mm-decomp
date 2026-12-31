#include "game/gxGameState.h"
#include "game/TouchScreenBase.h"

void gxGameState::SwitchOrientation()
{
}

void gxGameState::Pause()
{
}

bool gxGameState::isKindOf(int value)
{
    return 0;
}

void gxGameState::Resume()
{
}

void gxGameState::Release()
{
}

int gxGameState::Create()
{
    return 0;
}

gxGameState *gxGameState::GetParent(int value)
{
    int i;
    if (static_cast<unsigned int>(value) >= 0xd) {
        printf("assert %s failed(%d) %s\n", "level >= 0 && level <= GAME_STATES_STACK_SIZE", 0x25, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameStates/GameStates.cpp");
    }
    gxGameState *a_gxGameState = m_unk_C;
    for (i = 0; i < value; i = i + 1) {
        a_gxGameState = a_gxGameState->m_unk_C;
        if (!a_gxGameState) {
            return 0;
        }
    }
    return a_gxGameState;
}

gxGameState::gxGameState() : m_unk_C(0)
{
}

gxGameState::~gxGameState()
{
    m_unk_C = 0;
}

void gxGameState::ResetControls()
{
    const std::list<TouchScreenBase *>::iterator end = m_unk_4.end();
    for (std::list<TouchScreenBase *>::iterator it = m_unk_4.begin(); it != end; ++it)
        (*it)->ResetTouch();
}
