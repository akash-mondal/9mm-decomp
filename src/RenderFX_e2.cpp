#include "game/RenderFX.h"
#include "gameswf/character.h"
#include "gameswf/cxform.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include <float.h>
#include "functions.h"
#include "globals.h"

gameswf::edit_text_character* RenderFX::Find(const char* name)
{
    gameswf::character* character = Find(name, m_character);
    if (!character) {
        character = Find(name, m_root.m_traits_info->m_root_movie.m_traits_info);
    }

    if (!character) {
        character = static_cast<gameswf::character*>(
            m_root.m_traits_info->get_root_movie()->find_target(name));
        if (character)
            character = !character->is(1) ? 0 : character;
    }

    return static_cast<gameswf::edit_text_character*>(character);
}

void RenderFX::GotoFrame(const char* name, int frame, bool stop)
{
    gameswf::edit_text_character* character = Find(name);
    if (character) {
        GotoFrame(character, frame, stop);
    }
}

void RenderFX::SetVisible(const char* name, bool visible)
{
    gameswf::edit_text_character* character = Find(name);
    if (character) {
        character->m_unk_9B = visible;
    }
}

void RenderFX::SetViewport(int x, int y, int width, int height)
{
    gameswf::root* root = m_unk_38.m_traits_info->get_root();
    if (root) {
        root->add_ref();
        root->set_display_viewport(x, y, width, height);
        root->drop_ref();
    } else {
        root->set_display_viewport(x, y, width, height);
    }
}

void RenderFX::Render()
{
    gameswf::root* root = m_unk_38.m_traits_info->get_root();
    if (root) {
        root->add_ref();
        root->display();
        root->drop_ref();
    } else {
        root->display();
    }
}

void RenderFX::SetAlpha(const char* name, float alpha)
{
    gameswf::edit_text_character* character = Find(name);
    if (!character) {
        return;
    }

    gameswf::cxform transform = gameswf::cxform::identity;
    if (!(alpha >= -FLT_MAX && alpha <= FLT_MAX)) {
        alpha = 0.0f;
    }
    transform.m_unk_18 = alpha;
    character->set_cxform(transform);
}

void RenderFX::SetPosition(const char* name, int x, int y)
{
    SetPosition(Find(name), x, y);
}

bool RenderFX::GotoFrame(gameswf::character* character, const char* frameName, bool stop)
{
    if (!character || !character->is(2)) {
        return false;
    }

    {
        gameswf::tu_stringi label(frameName);
        if (!character->goto_labeled_frame(label)) {
            return false;
        }
    }

    character->set_play_state(static_cast<gameswf::character::play_state>(!stop));
    return true;
}

void RenderFX::GotoFrame(const char* name, const char* frameName, bool stop)
{
    GotoFrame(Find(name), frameName, stop);
}

bool RenderFX::PlayAnim(gameswf::character* character, const char* animation, int animationIndex)
{
    return GotoFrame(character, animation, true);
}

void RenderFX::SetEnabled(gameswf::character* character, bool enabled)
{
    if (character && character->is(2)) {
        gameswf::sprite_instance* sprite = static_cast<gameswf::sprite_instance*>(character);
        if (sprite->m_unk_EA != enabled) {
            if (!(m_inputBehavior & 0x40)) {
                if (enabled) {
                    if (!GotoFrame(character, "activated", true)) {
                        GotoFrame(character, "focus_out", true);
                    }
                } else {
                    GotoFrame(character, "disabled", true);
                }
            }
            sprite->m_unk_EA = enabled;
        }
    }
}

void RenderFX::SetText(gameswf::character* character, const char* text, bool update)
{
    if (character && character->is(0x20)) {
        gameswf::tu_string value(text);
        static_cast<gameswf::edit_text_character*>(character)->set_text_value(value, update);
    }
}

unsigned int RenderFX::GetTextHeight(const char *text)
{
    gameswf::edit_text_character *a_edit_text_character = Find(text);
    if (a_edit_text_character) {
        return static_cast<int>((a_edit_text_character->m_rect.m_unk_C - a_edit_text_character->m_rect.m_unk_8) / 2e+01f);
    }
    return 0;
}

unsigned int RenderFX::GetTextWidth(const char *text)
{
    gameswf::edit_text_character *a_edit_text_character = Find(text);
    if (a_edit_text_character) {
        return static_cast<int>((a_edit_text_character->m_rect.m_unk_4 - a_edit_text_character->m_rect.m_unk_0) / 2e+01f);
    }
    return 0;
}
