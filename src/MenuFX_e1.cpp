#include "game/MenuFX.h"
#include "game/MenuState.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/smart_ptr_proxy.h"
#include "gameswf/weak_proxy.h"
#include "functions.h"
#include "globals.h"

void MenuFX::OnEvent(RenderFX::Event &event)
{
    if (m_unk_114.m_unk_4 <= 0)
        return;

    GetStateHandler(event.m_character)->OnEvent(event);
}

bool MenuFX::CanHandleEvent(RenderFX::Event &event)
{
    if (m_unk_114.m_unk_4 <= 0)
        return true;

    MenuFX::State *state = GetStateHandler(event.m_character);
    return state->CanHandleEvent(event);
}

MenuFX::State *MenuFX::GetStateHandler(gameswf::character *character)
{
    for (int index = m_unk_114.m_unk_4 - 1; index >= 0; --index) {
        for (gameswf::character *current = character; current;) {
            MenuFX::State *state = m_unk_114.m_unk_0[index];
            if (state->m_unk_48.m_player != NULL) {
                if (!state->m_unk_48.m_unk_0->m_unk_4) {
                    reinterpret_cast<gameswf::smart_ptr_proxy *>(&state->m_unk_48)
                        ->set_ref(0);
                    state->m_unk_48.m_player = 0;
                } else {
                    if (state->m_unk_48.m_player == current)
                        return state;
                }
            }

            if (current->m_smart_ptr_proxy.m_player &&
                !current->m_smart_ptr_proxy.m_unk_0->m_unk_4) {
                reinterpret_cast<gameswf::smart_ptr_proxy *>(
                    &current->m_smart_ptr_proxy)->set_ref(0);
                current->m_smart_ptr_proxy.m_player = 0;
            }
            current = current->m_smart_ptr_proxy.m_player;
        }
    }

    return GetCurrentState();
}

void MenuFX::PushMenu(const char *name)
{
    SetMenu(name, true);
}

void MenuFX::SwitchMenu(const char *name)
{
    SetMenu(name, false);
}

void MenuFX::PopAll()
{
    while (m_unk_114.m_unk_4 > 0) {
        int last = m_unk_114.m_unk_4 - 1;
        m_unk_114.m_unk_0[last]->Hide();
        last = m_unk_114.m_unk_4 - 1;
        m_unk_114.m_unk_0[last]->m_unk_58 = 2;
        m_unk_114.resize(m_unk_114.m_unk_4 - 1);
    }
    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
}

void MenuFX::RegisterState(MenuFX::State *state, const char *name)
{
    state->m_menuFX = this;
    m_unk_104.append(&state, 1);
    if (name == NULL)
        name = state->pad_8;

    gameswf::edit_text_character *character = Find(name);
    state->m_unk_48 = character;
    character->m_unk_9B = false;
    state->Create();
}

void MenuFX::Unload()
{
    RenderFX::Unload();
    RenderFX::Controller *controllers = &m_controller;
    for (int index = 0; index < 4; ++index)
        controllers[index].Reset();
    m_unk_104.resize(0);
    m_unk_114.resize(0);
}

void MenuFX::OnFSCommand(const char *command, const char *args)
{
    if (m_unk_114.m_unk_4 > 0)
        GetCurrentState()->OnFSCommand(command, args);
}

MenuFX::MenuFX()
{
    m_unk_FC = static_cast<RenderFX::EventListener *>(this);
}

MenuState *MenuFX::GetState(const char *name)
{
    for (int index = 0; index < m_unk_104.m_unk_4; index++) {
        MenuState *state = static_cast<MenuState *>(m_unk_104.m_unk_0[index]);
        if (!strcmp(state->pad_8, name))
            return state;
    }
    return NULL;
}

MenuFX::State *MenuFX::GetCurrentState()
{
    if (m_unk_114.m_unk_4 > 0)
        return m_unk_114.m_unk_0[m_unk_114.m_unk_4 - 1];
    return NULL;
}

MenuFX::~MenuFX()
{
}
