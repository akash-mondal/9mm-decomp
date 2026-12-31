// gameswf r1714 (public domain, Thatcher Ulrich / Vitaly Alexeev)
#include "gameswf/shape_character_def.h"
#include "gameswf/mesh_set.h"
#include "functions.h"

namespace gameswf {

mesh_set::layer::~layer()
{
    for (int i = 0; i < m_unk_10.size(); ++i) {
        destruct(m_unk_10[i]);
    }
    mesh **meshes = reinterpret_cast<mesh **>(m_unk_0);
    for (int i = 0; i < m_unk_4; ++i) {
        destruct(meshes[i]);
    }
}

shape_character_def::~shape_character_def()
{
    for (int i = 0; i < m_unk_78.size(); ++i) {
        delete m_unk_78[i];
    }
}

}
