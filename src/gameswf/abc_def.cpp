#include "gameswf/abc_def.h"

namespace gameswf {

as_3_function *abc_def::get_class_constructor(tu_string &name) const
{
    instance_info *info = m_unk_9C[0].get_ptr();
    if (info != NULL)
        return m_unk_7C[info->m_unk_2C].get_ptr();
    return NULL;
}

abc_def::~abc_def()
{
}

abc_def::abc_def(player *player)
{
}

}
