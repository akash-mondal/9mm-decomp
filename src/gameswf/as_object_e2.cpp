#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/smart_ptr_proxy.h"

void gameswf::as_object::advance(float value)
{
}

bool gameswf::as_object::is(int value) const
{
    return value == 0;
}

gameswf::root *gameswf::as_object::get_root() const
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<const gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::player *a_player = m_smart_ptr_proxy.m_player;
    return a_player->get_root();
}

gameswf::as_object *gameswf::as_object::get_global() const
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<const gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::player *a_player = m_smart_ptr_proxy.m_player;
    return a_player->get_global();
}
