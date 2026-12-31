#include "gameswf/button_character_definition.h"
#include "gameswf/button_character_instance.h"
#include "gameswf/character.h"
#include "gameswf/player.h"
#include "functions.h"
#include "globals.h"

gameswf::button_character_definition::button_character_definition(gameswf::player *p)
    : character_def(p)
    , m_as_object(0)
{
}

namespace gameswf {
template<typename T> void destruct(const T *);
}

gameswf::button_character_definition::~button_character_definition()
{
    gameswf::destruct(m_as_object);
}

gameswf::character *gameswf::button_character_definition::create_character_instance(gameswf::character *a_character, int value)
{
    gameswf::player *a_player = get_player();
    gameswf::button_character_instance *a_button_character_instance = new (swf::MEM_HINT_0) gameswf::button_character_instance(a_player, this, a_character, value);
    return a_button_character_instance;
}
