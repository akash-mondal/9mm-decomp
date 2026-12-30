#include "gameswf/player.h"
#include "gameswf/as_object.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/root.h"
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/smart_ptr.h"

gameswf::as_object *gameswf::player::get_stage() const
{
    return m_stage.m_traits_info;
}

gameswf::as_object *gameswf::player::get_global() const
{
    return m_global.m_traits_info;
}

void gameswf::player::set_workdir(const char *value)
{
    m_unk_4C.operator=(value);
}

void gameswf::player::set_as_garbage()
{
    m_unk_30 = m_unk_30 + 1;
}

gameswf::root *gameswf::player::get_root()
{
    if (m_unk_44.m_player && !m_unk_44.m_weak_proxy->m_unk_4) {
        m_unk_44.set_ref(0);
        m_unk_44.m_player = 0;
    }
    return reinterpret_cast<gameswf::root *>(m_unk_44.m_player);
}

void gameswf::player::clear_unused_instances()
{
    reinterpret_cast<gameswf::array<gameswf::smart_ptr<gameswf::character> > *>(&m_display_list.m_unk_4)->resize(0);
    m_unk_BC.resize(0);
    m_unk_CC.resize(0);
}
