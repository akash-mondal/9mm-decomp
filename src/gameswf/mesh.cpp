#include "gameswf/mesh.h"
#include "gameswf/array.h"
#include "gameswf/tu_file.h"
#include "functions.h"
#include "globals.h"

void gameswf::mesh::input_cached_data(gameswf::tu_file *a_tu_file)
{
    gameswf::read_coord_array(a_tu_file, reinterpret_cast<gameswf::array<float> *>(this));
    gameswf::read_coord_array(a_tu_file, &m_unk_10);
}

void gameswf::mesh::output_cached_data(gameswf::tu_file *a_tu_file)
{
    gameswf::write_coord_array(a_tu_file, *reinterpret_cast<gameswf::array<float> *>(this));
    gameswf::write_coord_array(a_tu_file, m_unk_10);
}
