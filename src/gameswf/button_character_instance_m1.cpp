#include "gameswf/button_character_definition.h"
#include "gameswf/button_character_instance.h"
#include "gameswf/button_record.h"
#include "gameswf/character_def.h"
#include "gameswf/matrix.h"
#include "gameswf/movie_definition_sub.h"

namespace gameswf {

void button_character_instance::advance(float delta_time)
{
    do_mouse_drag();
    matrix mat = *reinterpret_cast<const matrix *>(get_world_matrix());

    for (int i = 0; i < m_character_def->m_unk_24.size(); i++) {
        button_record &rec = m_character_def->m_unk_24[i];
        if (m_unk_A4[i] == NULL) {
            continue;
        }

        matrix sub_matrix = mat;
        sub_matrix.concatenate(rec.m_matrix);

        if (((m_unk_BC == 0) && rec.m_unk_5) ||
            ((m_unk_BC == 1) && rec.m_unk_3) ||
            ((m_unk_BC == 2) && rec.m_unk_4)) {
            m_unk_A4[i]->advance(delta_time);
        } else {
            m_unk_A4[i]->this_alive();
        }
    }
}

button_character_instance::button_character_instance(
    player *pl,
    button_character_definition *def,
    character *parent,
    int id)
    : character(pl, parent, id, 1)
    , m_character_def(def)
    , m_unk_A4()
    , m_unk_B4(0)
    , m_unk_B8(0)
    , m_unk_BC(0)
{
    if (m_character_def) {
        m_character_def->add_ref();
    }
    int r_num = m_character_def->m_unk_24.size();
    m_unk_A4.resize(r_num);

    movie_definition *md = get_movie_definition();
    movie_definition_sub *movie_def = (md && md->is(9)) ? static_cast<movie_definition_sub *>(md) : NULL;

    for (int r = 0; r < r_num; r++) {
        button_record *bdef = &m_character_def->m_unk_24[r];

        if (bdef->m_unk_C == 0) {
            bdef->m_unk_C = reinterpret_cast<int>(movie_def->get_character_def(bdef->m_unk_8));
        }

        const matrix &mat = m_character_def->m_unk_24[r].m_matrix;
        const cxform &cxf = m_character_def->m_unk_24[r].m_cxform;

        character_def *cdef = reinterpret_cast<character_def *>(bdef->m_unk_C);
        smart_ptr<character> ch = cdef->create_character_instance(this, id);
        m_unk_A4[r] = ch;
        ch->set_matrix(mat);
        ch->set_cxform(cxf);
    }
}

}
