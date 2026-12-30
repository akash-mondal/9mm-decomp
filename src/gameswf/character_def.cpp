#include "gameswf/character_def.h"
#include "gameswf/character.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/rect.h"
#include "gameswf/tu_file.h"
#include "gameswf/stream.h"
#include "gameswf/as_function.h"
#include "gameswf/player.h"
#include "gameswf/weak_ptr.h"
#include "gameswf/weak_proxy.h"

void gameswf::character_def::display(gameswf::character *a_character)
{
}

gameswf::as_function *gameswf::character_def::instanciate_class(gameswf::character *a_character) const
{
    return 0;
}

void gameswf::character_def::csm_textsetting(gameswf::stream *a_stream, int value)
{
}

void gameswf::character_def::input_cached_data(gameswf::tu_file *a_tu_file)
{
}

void gameswf::character_def::output_cached_data(gameswf::tu_file *a_tu_file, const gameswf::cache_options &cache_options2)
{
}

void gameswf::character_def::get_bound(gameswf::rect *a_rect)
{
}

bool gameswf::character_def::point_test_local(float value, float value2)
{
    return 0;
}

bool gameswf::character_def::is(int value) const
{
    return value == 10;
}

gameswf::character_def::character_def(gameswf::player *a_player)
{
    m_unk_C = -1;
    m_unk_10.m_weak_proxy = 0;
    m_unk_10.m_player = 0;
    m_unk_18.m_weak_proxy = 0;
    m_unk_18.m_player = 0;
    reinterpret_cast<gameswf::weak_ptr<gameswf::player> *>(&m_unk_18)->operator=(a_player);
}

gameswf::character_def::~character_def()
{
    int number;
    int number2;
    gameswf::weak_proxy *a_weak_proxy = m_unk_18.m_weak_proxy;
    if (a_weak_proxy != 0 && (number2 = a_weak_proxy->m_unk_0 - 1, (a_weak_proxy->m_unk_0 = number2, !number2))) {
        gameswf::free_internal(a_weak_proxy, 0);
    }
    a_weak_proxy = m_unk_10.m_weak_proxy;
    if (a_weak_proxy != 0 && (number = a_weak_proxy->m_unk_0 - 1, (a_weak_proxy->m_unk_0 = number, !number))) {
        gameswf::free_internal(a_weak_proxy, 0);
    }
}
