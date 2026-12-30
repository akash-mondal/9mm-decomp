#include "gameswf/do_action.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"

bool gameswf::do_action::is_action_tag() const
{
    return 1;
}

void gameswf::do_action::execute(gameswf::character *a_character)
{
    a_character->add_action_buffer(&m_action_buffer);
}

int gameswf::do_action::get_action_offset() const
{
    return m_action_buffer.m_unk_8;
}
