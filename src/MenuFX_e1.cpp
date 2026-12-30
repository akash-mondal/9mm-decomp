#include "game/MenuFX.h"
#include "game/MenuState.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/weak_proxy.h"

extern char g_00557ac8[];
extern char g_00557b04[];

MenuFX::MenuFX()
{
    void *primaryVTable = g_00557ac8;
    void *secondaryVTable = g_00557b04;
    __builtin_memcpy(static_cast<RenderFX *>(this), &primaryVTable,
                     sizeof(primaryVTable));
    __builtin_memcpy(static_cast<RenderFX::EventListener *>(this),
                     &secondaryVTable, sizeof(secondaryVTable));
    m_unk_FC = static_cast<RenderFX::EventListener *>(this);
}

MenuFX::State *MenuFX::GetCurrentState()
{
    if (m_unk_114.m_unk_4 > 0)
        return m_unk_114.m_unk_0[m_unk_114.m_unk_4 - 1];
    return NULL;
}

MenuState *MenuFX::GetState(const char *name)
{
    for (int index = 0; index < m_unk_104.m_unk_4; ++index) {
        MenuFX::State *state = m_unk_104.m_unk_0[index];
        if (strcmp(state->pad_8, name) == 0)
            return static_cast<MenuState *>(state);
    }
    return NULL;
}

void MenuFX::OnFSCommand(const char *command, const char *args)
{
    if (m_unk_114.m_unk_4 > 0)
        GetCurrentState()->OnFSCommand(command, args);
}

void MenuFX::Unload()
{
    RenderFX::Unload();
    m_controller.Reset();
    m_unk_80.Reset();
    m_unk_A8.Reset();
    m_unk_D0.Reset();
    m_unk_104.resize(0);
    m_unk_114.resize(0);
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

void MenuFX::PopAll()
{
    while (m_unk_114.m_unk_4 > 0) {
        m_unk_114.m_unk_0[m_unk_114.m_unk_4 - 1]->Hide();
        m_unk_114.m_unk_0[m_unk_114.m_unk_4 - 1]->m_unk_58 = 2;
        m_unk_114.resize(m_unk_114.m_unk_4 - 1);
    }
    m_character = m_root.m_traits_info->m_root_movie.m_traits_info;
}

MenuFX::~MenuFX()
{
    void *primaryVTable = g_00557ac8;
    void *secondaryVTable = g_00557b04;
    __builtin_memcpy(static_cast<RenderFX *>(this), &primaryVTable,
                     sizeof(primaryVTable));
    __builtin_memcpy(static_cast<RenderFX::EventListener *>(this),
                     &secondaryVTable, sizeof(secondaryVTable));
    m_unk_114.release_buffer();
    m_unk_104.release_buffer();
}

void MenuFX::SwitchMenu(const char *name)
{
    SetMenu(name, false);
}

void MenuFX::PushMenu(const char *name)
{
    SetMenu(name, true);
}

MenuFX::State *MenuFX::GetStateHandler(gameswf::character *character)
{
    int index = m_unk_114.m_unk_4;

    while (index > 0) {
        MenuFX::State *state = m_unk_114.m_unk_0[--index];
        for (gameswf::character *current = character; current;) {
            state->m_unk_48.check_proxy();
            if (current == state->m_unk_48.m_player)
                return state;

            current->m_smart_ptr_proxy.check_proxy();
            current = current->m_smart_ptr_proxy.m_player;
        }
    }

    return GetCurrentState();
}

bool MenuFX::CanHandleEvent(RenderFX::Event &event)
{
    if (m_unk_114.m_unk_4 <= 0)
        return true;

    MenuFX::State *state = GetStateHandler(event.m_character);
    return state->CanHandleEvent(event);
}

void MenuFX::OnEvent(RenderFX::Event &event)
{
    if (m_unk_114.m_unk_4 <= 0)
        return;

    GetStateHandler(event.m_character)->OnEvent(event);
}

