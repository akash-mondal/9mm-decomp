#include "gameswf/glyph_provider.h"
#include "functions.h"
#include "globals.h"

void gameswf::glyph_provider::clear()
{
    m_unk_24.clear();
    if (m_texture_cache) {
        m_texture_cache->reset();
    }
}
