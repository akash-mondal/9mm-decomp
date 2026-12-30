#include "gameswf/ref_counted.h"
#include "functions.h"
#include "globals.h"

void gameswf::ref_counted::add_ref() const
{
    m_unk_4 = m_unk_4 + 1;
}
