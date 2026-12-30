#include "gameswf/sprite_instance.h"
#include "functions.h"
#include "globals.h"

void gameswf::sprite_instance::set_fps(float value)
{
    m_root->set_frame_rate(value);
}
