#include "gameswf/scene_node.h"
#include "functions.h"
#include "globals.h"

void gameswf::scene_node::get_world_mouse(int &value, int &value2)
{
    update_inverse_transform();
    value = static_cast<int>(m_point.m_unk_0);
    value2 = static_cast<int>(m_point.m_unk_4);
}
