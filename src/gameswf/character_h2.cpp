#include "gameswf/character.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {

bool character::is_alive() const
{
    bool result = false;
    if (m_unk_94 != 0)
        result = true;
    else if (m_smart_ptr_proxy.get_ptr() == NULL)
        result = m_unk_38 == -1;
    return result;
}

} // namespace gameswf
