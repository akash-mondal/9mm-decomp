#include "gameswf/image_base.h"
#include "functions.h"
#include "globals.h"

gameswf::image_base::~image_base()
{
    if (m_unk_8) {
        gameswf::free_internal(m_unk_8, 0);
        m_unk_8 = 0;
    }
}
