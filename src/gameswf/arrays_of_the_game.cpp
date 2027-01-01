// The containers of gameswf for the types of the game.
// Bodies from gameswf/base/container.h (public domain, by Thatcher Ulrich).
#include "gameswf/array.h"
#include "gameswf/character.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/root.h"
#include "gameswf/player.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/rgba.h"
#include "functions.h"
#include "game/BufferedRenderer.h"
#include "game/MenuFX.h"
#include "game/RenderFX.h"
#include "game/Vertex.h"
#include "glitch/core/vector2d.h"
#include <new>

struct RenderFX::SearchIndex::Entry {
    char m_name[0x100];
    gameswf::character *m_character;
};

namespace gameswf {

// a corner of a mesh of triangles
struct vertex {
    vertex() : m_color(255, 255, 255, 255) {}

    float m_x;
    float m_y;
    rgba m_color;
    float m_u;
    float m_v;
    float m_w;
};

template<typename T0> void array<T0>::release_buffer() throw()
{
    resize(0);
    reserve(0);
}

template<typename T0> void array<T0>::resize(int new_size) throw()
{
    int old_size = m_unk_4;

    // Destruct old elements (if we're shrinking).
    {for (int i = new_size; i < old_size; i++) {
        (m_unk_0 + i)->~T0();
    }}

    if (new_size != 0 && new_size > m_unk_8) {
        reserve(new_size + (new_size >> 1));
    }

    // Copy default T into new elements.
    {for (int i = old_size; i < new_size; i++) {
        new (m_unk_0 + i) T0();
    }}

    m_unk_4 = new_size;
}

template<typename T0> void array<T0>::reserve(int rsize) throw()
{
    if (m_unk_C) return;

    int old_size = m_unk_8;
    m_unk_8 = rsize;

    // Resize the buffer.
    if (m_unk_8 == 0) {
        if (m_unk_0) {
            free_internal(m_unk_0, sizeof(T0) * old_size);
        }
        m_unk_0 = 0;
    } else {
        if (m_unk_0) {
            m_unk_0 = (T0 *)realloc_internal(m_unk_0, sizeof(T0) * m_unk_8, sizeof(T0) * old_size, (swf::MemHint)0);
        } else {
            m_unk_0 = (T0 *)malloc_internal(sizeof(T0) * m_unk_8, (swf::MemHint)0);
        }
    }
}

template<typename T0> void smart_ptr<T0>::set_ref(T0 *ptr) throw()
{
    if (ptr != m_traits_info) {
        if (m_traits_info)
            counted()->drop_ref();
        m_traits_info = ptr;
        if (m_traits_info)
            counted()->add_ref();
    }
}

#define ARRAY_OF(...) \
    template void array<__VA_ARGS__ >::reserve(int) throw(); \
    template void array<__VA_ARGS__ >::resize(int) throw(); \
    template void array<__VA_ARGS__ >::release_buffer() throw();

ARRAY_OF(MenuFX::State *)
ARRAY_OF(character *)
ARRAY_OF(RenderFX::SearchIndex::Entry)
ARRAY_OF(RenderFX::DepthSearchEntry)
ARRAY_OF(array<glitch::core::vector2d<float> >)
ARRAY_OF(glitch::core::vector2d<float>)
ARRAY_OF(Vertex)
ARRAY_OF(BufferedRenderer::Batch)
ARRAY_OF(tu_stringi)
ARRAY_OF(vertex)
ARRAY_OF(grid_entry_box<float, bool> *)

template void smart_ptr<root>::set_ref(root *) throw();
template void smart_ptr<player>::set_ref(player *) throw();

}
