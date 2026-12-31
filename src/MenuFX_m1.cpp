#include "game/MenuFX.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_proxy.h"
#include <string.h>

static inline MenuFX::State *StateAt(const gameswf::array<MenuFX::State *> &states, int index)
{
    return states.m_unk_0[index];
}

static inline MenuFX::State *FindState(const gameswf::array<MenuFX::State *> &states, const char *name)
{
    for (int i = 0; i < states.m_unk_4; ++i) {
        MenuFX::State *state = StateAt(states, i);
        if (strcmp(state->pad_8, name) == 0)
            return state;
    }
    return 0;
}

static inline void CheckProxy(gameswf::weak_ptr<gameswf::character> *ptr)
{
    if (ptr->m_player) {
        if (!ptr->m_unk_0->m_unk_4) {
            reinterpret_cast<gameswf::smart_ptr_proxy *>(ptr)->set_ref(0);
            ptr->m_player = 0;
        }
    }
}

static inline gameswf::character *GetCharacter(gameswf::weak_ptr<gameswf::character> &ptr)
{
    CheckProxy(&ptr);
    return ptr.m_player;
}

static inline bool HasControllerCharacter(RenderFX *fx)
{
    for (int i = 0; i < 4; ++i) {
        if (fx->m_controller[i].m_unk_1C.m_traits_info)
            return true;
    }
    return false;
}

void MenuFX::PopMenu()
{
    State *state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->LostFocus();

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->Hide();

    if (!(m_inputBehavior & 0x40)) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        GotoFrame(GetCharacter(state->m_unk_48), "hide", true);
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_58 = 2;

    if (m_inputBehavior & 8) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (GetCharacter(state->m_unk_48)->is(2)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            static_cast<gameswf::sprite_instance *>(GetCharacter(state->m_unk_48))->m_unk_EA = false;
        }
    }

    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
    m_unk_114.resize(m_unk_114.m_unk_4 - 1);

    if (m_unk_114.m_unk_4 <= 0)
        return;

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    GetCharacter(state->m_unk_48)->m_unk_9B = true;

    if (m_inputBehavior & 8) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (GetCharacter(state->m_unk_48)->is(2)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            static_cast<gameswf::sprite_instance *>(GetCharacter(state->m_unk_48))->m_unk_EA = true;
        }
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    m_character = GetCharacter(state->m_unk_48);

    if (!(m_inputBehavior & 0x40)) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (!GotoFrame(GetCharacter(state->m_unk_48), "focus_in", true)) {
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            GotoFrame(GetCharacter(state->m_unk_48), "show", true);
        }
    }

    if (m_inputBehavior & 1) {
        state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        if (GetCharacter(state->m_unk_50)) {
            ResetFocus(0);
            state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
            SetFocus(GetCharacter(state->m_unk_50), 0);
        }
    }

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->GotFocus();

    state = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
    state->m_unk_58 = 3;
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
        if (GetCharacter(state->m_unk_48)->m_unk_9B) {
            state = StateAt(m_unk_114, i);
            state->UpdateBackground(deltaTime);
        }
    }

    for (int i = 0; i < m_unk_104.m_unk_4; ++i) {
        State *state = StateAt(m_unk_104, i);
        if (state->m_unk_58 != 2)
            continue;

        if (GetCharacter(state->m_unk_48)->get_play_state() != 1)
            continue;

        state = StateAt(m_unk_104, i);
        if (!GetCharacter(state->m_unk_48)->m_unk_9B)
            continue;

        if (!HasControllerCharacter(this)) {
            state = StateAt(m_unk_104, i);
            GetCharacter(state->m_unk_48)->m_unk_9B = false;
        }
    }
}

void MenuFX::SetMenu(const char *name, bool push)
{
    State *state = FindState(m_unk_104, name);
    if (!state)
        return;

    if (m_unk_114.m_unk_4 > 0) {
        State *previous = StateAt(m_unk_114, m_unk_114.m_unk_4 - 1);
        previous->LostFocus();
        if (!push)
            previous->Hide();

        if (!(m_inputBehavior & 0x40)) {
            if (push && GotoFrame(GetCharacter(previous->m_unk_48), "focus_out", true))
                previous->m_unk_58 = 4;
            else if (GotoFrame(GetCharacter(previous->m_unk_48), "hide", true))
                previous->m_unk_58 = 2;
        }

        previous->m_unk_50 = m_controller[0].m_unk_10.m_traits_info;

        if (m_inputBehavior & 8) {
            if (GetCharacter(state->m_unk_48)->is(2)) {
                static_cast<gameswf::sprite_instance *>(GetCharacter(previous->m_unk_48))->m_unk_EA = false;
            }
        }
    }

    if (!push)
        m_unk_114.resize(m_unk_114.m_unk_4 - 1);
    m_unk_114.append(&state, 1);

    GetCharacter(state->m_unk_48)->m_unk_9B = true;

    if (m_inputBehavior & 8) {
        if (GetCharacter(state->m_unk_48)->is(2)) {
            static_cast<gameswf::sprite_instance *>(GetCharacter(state->m_unk_48))->m_unk_EA = true;
        }
    }

    m_character = GetCharacter(state->m_unk_48);

    if (!(m_inputBehavior & 0x40)) {
        GotoFrame(GetCharacter(state->m_unk_48), "show", true);
    }

    if (m_inputBehavior & 1)
        SetFocusDefault();

    state->Show();
    state->GotFocus();
    state->m_unk_58 = 1;
}

