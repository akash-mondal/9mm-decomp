#include "game/RenderFX.h"

namespace gameswf {
template<typename T> void destruct(const T *) throw();
}

RenderFX::SearchIndex::~SearchIndex()
{
    Clear();
}

void RenderFX::SearchIndex::Clear() throw()
{
    typedef gameswf::hash<gameswf::tu_string,
        gameswf::array<RenderFX::SearchIndex::Entry>*,
        gameswf::string_hash_functor<gameswf::tu_string> > Entries;

    for (Entries::iterator it = m_unk_0.begin(); it != m_unk_0.end(); ++it)
        gameswf::destruct(it->second);
    m_unk_0.clear();
}
