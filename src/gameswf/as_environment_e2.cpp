#include "gameswf/as_environment.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/smart_ptr_proxy.h"
#include "functions.h"
#include "globals.h"

gameswf::root *gameswf::as_environment::get_root() const
{
    if (m_smart_ptr_proxy.m_player && !m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<const gameswf::smart_ptr_proxy *>(&m_smart_ptr_proxy)->set_ref(0);
        m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::player *a_player = m_smart_ptr_proxy.m_player;
    return a_player->get_root();
}
