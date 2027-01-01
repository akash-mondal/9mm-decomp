// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/root.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/character.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/player.h"
#include "gameswf/point.h"
#include "gameswf/rect.h"
#include "gameswf/render_handler.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include "globals.h"

namespace gameswf {

extern render_handler *s_render_handler;

void character::notify_need_advance()
{
    character *node = this;
    while (true) {
        node->m_unk_9D = true;
        if (!node->m_smart_ptr_proxy.get_ptr())
            break;
        node = node->m_smart_ptr_proxy.get_ptr();
    }
}

} // namespace gameswf
