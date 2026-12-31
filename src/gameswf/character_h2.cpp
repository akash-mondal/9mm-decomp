#include "gameswf/character.h"
#include "gameswf/smart_ptr.h"

namespace gameswf {

bool character::is_alive() const
{
    if (m_unk_94 != 0)
        return true;
    if (m_smart_ptr_proxy.get_ptr() == NULL)
        return m_unk_38 == -1;
    return false;
}

} // namespace gameswf
