#include "game/gxStateStack.h"
#include "game/gxGameState.h"

void gxStateStack::ClearStateStack()
{
    while (m_unk_34 >= 0) {
        gxGameState *state = m_states[m_unk_34];
        state->Release();
        delete state;
        --m_unk_34;
    }
}

gxGameState *gxStateStack::CurrentState()
{
    if (m_unk_34 < 0) {
        return NULL;
    }
    return m_states[m_unk_34];
}

void gxStateStack::ResetTouch()
{
}

void gxStateStack::PopState()
{
    if (m_unk_34 < 0) {
        printf("assert %s failed(%d) %s\n", "_nStateIndex >= 0", 0x59,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameStates/StatesStack.cpp");
    }

    gxGameState *state = m_states[m_unk_34];
    state->Release();
    --m_unk_34;
    delete state;

    if (m_unk_34 >= 0) {
        m_states[m_unk_34]->Resume();
        if (m_unk_34 >= 0 && m_states[m_unk_34]) {
            m_states[m_unk_34]->ResetControls();
        }
    }
}

void gxStateStack::PushState(gxGameState *state)
{
    if (m_unk_34 >= 0) {
        gxGameState *current = m_states[m_unk_34];
        if (current) {
            current->ResetControls();
        }
    }

    if (!state) {
        printf("assert %s failed(%d) %s\n", "false && \"Tried to add a NULL state !!!\"", 0x3d,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameStates/StatesStack.cpp");
        ClearStateStack();
    }

    if (m_unk_34 > 11) {
        printf("assert %s failed(%d) %s\n", "_nStateIndex < GAME_STATES_STACK_SIZE", 0x41,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameStates/StatesStack.cpp");
    }

    gxGameState *parent = NULL;
    if (m_unk_34 >= 0) {
        gxGameState *pausedState = m_states[m_unk_34];
        if (pausedState) {
            pausedState->Pause();
        }
        if (m_unk_34 >= 0) {
            parent = m_states[m_unk_34];
        }
    }

    state->m_unk_C = parent;
    ++m_unk_34;
    m_states[m_unk_34] = state;

    if (state->Create() < 0) {
        printf("assert %s failed(%d) %s\n", "false && \"Failed to create the current state!!!!\\n\"", 0x4e,
            "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/GameStates/StatesStack.cpp");
        ClearStateStack();
    }
}
