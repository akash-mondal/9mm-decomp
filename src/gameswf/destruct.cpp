// Objects that gameswf destroys by hand.
#include "gameswf/action_buffer.h"
#include "gameswf/counted_buffer.h"
#include "gameswf/grid_index_box.h"
#include "gameswf/line_strip.h"
#include "gameswf/mesh.h"
#include "gameswf/player_context.h"
#include "gameswf/tesselator_accepter.h"
#include "game/RenderFX.h"
#include "functions.h"

struct RenderFX::SearchIndex::Entry {
    char m_name[0x100];
    gameswf::character *m_character;
};

namespace gameswf {

template<typename T0> void destruct(const T0 *object)
{
    if (object) {
        object->~T0();
        free_internal(const_cast<T0 *>(object), 0);
    }
}

template<typename T0> void destructa(const T0 *objects, unsigned long count)
{
    if (objects) {
        for (int i = static_cast<int>(count) - 1; i >= 0; i--)
            objects[i].~T0();
        free_internal(const_cast<T0 *>(objects), 0);
    }
}

template void destruct(const action_buffer *);
template void destruct(const mesh *);
template void destruct(const line_strip *);
template void destruct(const tesselator_accepter *);
template void destruct(const player_context *);
template void destruct(const array<RenderFX::SearchIndex::Entry> *);
template void destructa(const array<grid_entry_box<float, bool> *> *, unsigned long);

template<typename T0, typename T1> grid_index_box<T0, T1>::~grid_index_box()
{
    const array<grid_entry_box<T0, bool> *> &entries = *m_unk_1C;
    for (int i = 0, n = entries.m_unk_4; i < n; i++) {
        if (entries.m_unk_0[i])
            free_internal(entries.m_unk_0[i], 0);
    }
    destructa(m_unk_1C, m_unk_10 * m_unk_14);
}
template grid_index_box<float, bool>::~grid_index_box();

}
