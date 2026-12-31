// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "gameswf/stringi_pointer.h"
#include "gameswf/tu_string.h"

namespace gameswf {

bool stringi_pointer::operator==(const stringi_pointer &other) const
{
    return m_tu_string == other.m_tu_string ||
           tu_string::stricmp(m_tu_string->c_str(), other.m_tu_string->c_str()) == 0;
}

} // namespace gameswf
