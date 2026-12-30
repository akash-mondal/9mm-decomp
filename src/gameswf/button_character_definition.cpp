#include "gameswf/button_character_definition.h"
#include "gameswf/button_character_instance.h"
#include "gameswf/character.h"
#include "gameswf/player.h"
#include "functions.h"
#include "globals.h"

gameswf::character *gameswf::button_character_definition::create_character_instance(gameswf::character *a_character, int value)
{
    if (m_unk_18.m_player && !m_unk_18.m_weak_proxy->m_unk_4) {
        m_unk_18.set_ref(0);
        m_unk_18.m_player = 0;
    }
    gameswf::player *a_player = reinterpret_cast<gameswf::player *>(m_unk_18.m_player);
    gameswf::button_character_instance *a_button_character_instance = new (swf::MEM_HINT_0) gameswf::button_character_instance(a_player, this, a_character, value);
    return a_button_character_instance;
}
