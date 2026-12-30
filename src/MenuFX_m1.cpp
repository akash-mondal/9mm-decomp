#include "game/MenuFX.h"
#include "gameswf/sprite_instance.h"
#include <string.h>

static inline MenuFX::State *StateAt(const gameswf::array<MenuFX::State *> &states, int index)
{
    return reinterpret_cast<MenuFX::State **>(const_cast<char *>(states.m_unk_0))[index];
}

void MenuFX::SetMenu(const char *name, bool push)
{
    State *state = 0;
    for (int i = 0; i < m_unk_104.m_unk_4; ++i) {
        State *candidate = StateAt(m_unk_104, i);
        if (strcmp(candidate->pad_8, name) == 0) {
            state = candidate;
            break;
        }
    }
    if (!state)
        return;

    if (m_unk_114.m_unk_4 > 0) {
        State *previous = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        previous->LostFocus();
        if (!push)
            previous->Hide();

        if (!(m_inputBehavior & 0x40)) {
            bool focusedOut = false;
            if (push) {
                previous->m_unk_48.check_proxy();
                if (GotoFrame(previous->m_unk_48.m_player, "focus_out", true)) {
                    previous->m_unk_58 = 4;
                    focusedOut = true;
                }
            }
            if (!focusedOut) {
                previous->m_unk_48.check_proxy();
                if (GotoFrame(previous->m_unk_48.m_player, "hide", true))
                    previous->m_unk_58 = 2;
            }
        }

        previous->m_unk_50 = m_controller.m_unk_10.m_traits_info;

        if (m_inputBehavior & 8) {
            state->m_unk_48.check_proxy();
            if (state->m_unk_48.m_player->is(2)) {
                previous->m_unk_48.check_proxy();
                static_cast<gameswf::sprite_instance *>(previous->m_unk_48.m_player)->m_unk_EA = false;
            }
        }
    }

    if (!push)
        m_unk_114.resize(m_unk_114.m_unk_4 - 1);
    m_unk_114.append(&state, 1);

    state->m_unk_48.check_proxy();
    state->m_unk_48.m_player->m_unk_9B = true;

    if (m_inputBehavior & 8) {
        state->m_unk_48.check_proxy();
        if (state->m_unk_48.m_player->is(2)) {
            state->m_unk_48.check_proxy();
            static_cast<gameswf::sprite_instance *>(state->m_unk_48.m_player)->m_unk_EA = true;
        }
    }

    state->m_unk_48.check_proxy();
    m_character = state->m_unk_48.m_player;

    if (!(m_inputBehavior & 0x40)) {
        state->m_unk_48.check_proxy();
        GotoFrame(state->m_unk_48.m_player, "show", true);
    }

    if (m_inputBehavior & 1)
        SetFocusDefault();

    state->Show();
    state->GotFocus();
    state->m_unk_58 = 1;
}

void MenuFX::Update(int deltaTime, bool paused)
{
    RenderFX::Update(deltaTime, paused);

    if (m_unk_114.m_unk_4 >= 1) {
        State *top = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        top->Update(deltaTime);
    }

    for (int i = m_unk_114.m_unk_4 - 2; i >= 0; --i) {
        State *state = StateAt(m_unk_114, i);
        state->m_unk_48.check_proxy();
        if (state->m_unk_48.m_player->m_unk_9B) {
            state = StateAt(m_unk_114, i);
            state->UpdateBackground(deltaTime);
        }
    }

    for (int i = 0; i < m_unk_104.m_unk_4; ++i) {
        State *state = StateAt(m_unk_104, i);
        if (state->m_unk_58 != 2)
            continue;

        state->m_unk_48.check_proxy();
        if (state->m_unk_48.m_player->get_play_state() != 1)
            continue;

        state = StateAt(m_unk_104, i);
        state->m_unk_48.check_proxy();
        if (!state->m_unk_48.m_player->m_unk_9B)
            continue;

        bool hasControllerCharacter = false;
        RenderFX::Controller *controllers = &m_controller;
        for (int c = 0; c < 4; ++c) {
            if (controllers[c].m_unk_1C.m_traits_info) {
                hasControllerCharacter = true;
                break;
            }
        }

        if (!hasControllerCharacter) {
            state = StateAt(m_unk_104, i);
            state->m_unk_48.check_proxy();
            state->m_unk_48.m_player->m_unk_9B = false;
        }
    }
}

void MenuFX::PopMenu()
{
    State *state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->LostFocus();

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->Hide();

    if (!(m_inputBehavior & 0x40)) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        state->m_unk_48.check_proxy();
        GotoFrame(state->m_unk_48.m_player, "hide", true);
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_58 = 2;

    if (m_inputBehavior & 8) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        state->m_unk_48.check_proxy();
        if (state->m_unk_48.m_player->is(2)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            state->m_unk_48.check_proxy();
            static_cast<gameswf::sprite_instance *>(state->m_unk_48.m_player)->m_unk_EA = false;
        }
    }

    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
    m_unk_114.resize(m_unk_114.m_unk_4 - 1);

    if (m_unk_114.m_unk_4 <= 0)
        return;

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_48.check_proxy();
    state->m_unk_48.m_player->m_unk_9B = true;

    if (m_inputBehavior & 8) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        state->m_unk_48.check_proxy();
        if (state->m_unk_48.m_player->is(2)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            state->m_unk_48.check_proxy();
            static_cast<gameswf::sprite_instance *>(state->m_unk_48.m_player)->m_unk_EA = true;
        }
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_48.check_proxy();
    m_character = state->m_unk_48.m_player;

    if (!(m_inputBehavior & 0x40)) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        state->m_unk_48.check_proxy();
        if (!GotoFrame(state->m_unk_48.m_player, "focus_in", true)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            state->m_unk_48.check_proxy();
            GotoFrame(state->m_unk_48.m_player, "show", true);
        }
    }

    if (m_inputBehavior & 1) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (state->m_unk_50.m_player) {
            state->m_unk_50.check_proxy();
            if (state->m_unk_50.m_player) {
                ResetFocus(0);
                state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
                state->m_unk_50.check_proxy();
                SetFocus(state->m_unk_50.m_player, 0);
            }
        }
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->GotFocus();

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_58 = 3;
}
