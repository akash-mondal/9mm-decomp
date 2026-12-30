#include "gameswf/display_list.h"
#include "functions.h"
#include "globals.h"

void gameswf::display_list::clear()
{
    while (m_unk_4 > 0) {
        remove(0);
    }
}
