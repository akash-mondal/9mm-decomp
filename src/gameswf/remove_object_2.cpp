#include "gameswf/remove_object_2.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/stream.h"

void gameswf::remove_object_2::execute_state(gameswf::character *a_character)
{
    execute(a_character);
}

gameswf::remove_object_2::~remove_object_2()
{
}

bool gameswf::remove_object_2::is_remove_tag() const
{
    return 1;
}

void gameswf::remove_object_2::read(gameswf::stream *a_stream, int value)
{
    if (value == 5) {
        m_unk_8 = static_cast<unsigned int>(a_stream->read_u16());
    }
    m_unk_4 = static_cast<unsigned int>(a_stream->read_u16());
}

void gameswf::remove_object_2::execute(gameswf::character *a_character)
{
    a_character->remove_display_object(m_unk_4, m_unk_8);
}
