#include "gameswf/as_key.h"

namespace gameswf {

as_key::~as_key()
{
}

bool as_key::is(int class_id) const
{
    if (class_id != 15)
        return class_id == 0;
    return true;
}

as_key::as_key(player *owner)
    : as_object(owner),
      m_unk_54(0)
{
    m_unk_38 = 0;
    m_unk_3C = 0;
    m_unk_40 = 0;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_4C = 0;
    m_unk_50 = 0;
}

}
