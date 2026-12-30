#include "gameswf/player.h"
#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"

gameswf::as_object *gameswf::player::get_stage() const
{
    return m_stage.m_traits_info;
}

gameswf::as_object *gameswf::player::get_global() const
{
    return m_global.m_traits_info;
}
