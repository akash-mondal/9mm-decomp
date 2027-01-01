#include "gameswf/shape_character_def.h"
#include "gameswf/rect.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/path.h"
#include "gameswf/tesselate_new/mesh_accepter.h"
#include "gameswf/tesselate/trapezoid_accepter.h"
#include "gameswf/character.h"
#include "gameswf/player.h"
#include "gameswf/smart_ptr_proxy.h"

void gameswf::shape_character_def::get_bound(gameswf::rect *a_rect)
{
    a_rect->m_unk_0 = m_unk_54.m_unk_0;
    a_rect->m_unk_4 = m_unk_54.m_unk_4;
    a_rect->m_unk_8 = m_unk_54.m_unk_8;
    a_rect->m_unk_C = m_unk_54.m_unk_C;
}

void gameswf::shape_character_def::flush_cache()
{
    int i;
    for (i = 0; i < m_unk_78.m_unk_4; i = i + 1) {
        gameswf::destruct(m_unk_78.m_unk_0[i]);
    }
    m_unk_78.resize(0);
}

void gameswf::shape_character_def::tesselate_new(float value, gameswf::tesselate_new::mesh_accepter *a_mesh_accepter) const
{
    int i;
    gameswf::tesselate_new::begin_shape(a_mesh_accepter, value);
    for (i = 0; i < m_unk_44.m_unk_4; i = i + 1) {
        gameswf::path *a_path = &m_unk_44.m_unk_0[i];
        if (a_path->m_unk_24) {
            gameswf::tesselate_new::end_shape();
            gameswf::tesselate_new::begin_shape(a_mesh_accepter, value);
        } else {
            a_path->tesselate_new();
        }
    }
    gameswf::tesselate_new::end_shape();
}

void gameswf::shape_character_def::tesselate(float value, gameswf::tesselate::trapezoid_accepter *a_trapezoid_accepter) const
{
    int i;
    gameswf::tesselate::begin_shape(a_trapezoid_accepter, value);
    for (i = 0; i < m_unk_44.m_unk_4; i = i + 1) {
        gameswf::path *a_path = &m_unk_44.m_unk_0[i];
        if (a_path->m_unk_24) {
            gameswf::tesselate::end_shape();
            gameswf::tesselate::begin_shape(a_trapezoid_accepter, value);
        } else {
            a_path->tesselate();
        }
    }
    gameswf::tesselate::end_shape();
}

gameswf::character *gameswf::shape_character_def::create_character_instance(gameswf::character *a_character, int value)
{
    gameswf::player *a_player = get_player();
    return a_player->create_generic_character(this, a_character, value);
}

void gameswf::shape_character_def::display(gameswf::character *a_character)
{
    if (a_character->m_smart_ptr_proxy.m_player && !a_character->m_smart_ptr_proxy.m_unk_0->m_unk_4) {
        reinterpret_cast<gameswf::smart_ptr_proxy *>(&a_character->m_smart_ptr_proxy)->set_ref(0);
        a_character->m_smart_ptr_proxy.m_player = 0;
    }
    gameswf::character *a_character2 = a_character->m_smart_ptr_proxy.m_player;
    display(a_character->m_unk_78, a_character->m_unk_58, a_character2->get_pixel_scale(), m_unk_24, m_unk_34);
}

bool gameswf::shape_character_def::point_test_local(float value, float value2)
{
    int i;
    if (!(m_unk_54.m_unk_0 > value) && !(m_unk_54.m_unk_4 < value) && !(m_unk_54.m_unk_8 > value2) && (i = 0, !(m_unk_54.m_unk_C < value2))) {
        for (; i < m_unk_44.m_unk_4; i = i + 1) {
            gameswf::path *a_path = m_unk_44.m_unk_0;
            if (a_path[i].point_test(value, value2)) {
                return 1;
            }
        }
    }
    return 0;
}

namespace gameswf {
static __attribute__((regparm(3))) void read_line_styles(array<line_style>* styles, stream* in, int tag_type, movie_definition_sub* m)
{
	int count = in->read_u8();
	if (count == 0xff) {
		count = in->read_u16();
	}
	if (count != 0) {
		int i = 0;
		int old = styles->size();
		styles->resize(count + old);
		do {
			(*styles)[old + i].read(in, tag_type, m);
			i++;
		} while (i < count);
	}
}
}

namespace gameswf {
static bool __attribute__((regparm(3))) read_fill_styles(array<fill_style>* styles, stream* in, int tag_type, movie_definition_sub* m)
{
	int count = in->read_u8();
	if (tag_type > 2) {
		if (count == 0xff) {
			count = in->read_u16();
		}
	}
	if (count != 0) {
		int base = styles->size();
		styles->resize(count + base);
		for (int i = 0; i < count; i++) {
			fill_style *fs = &(*styles)[base + i];
			fs->read(in, tag_type, m);
		}
	}
}
}
