#include "game/RenderFX.h"

namespace gameswf {
template<typename T> void destruct(const T *) throw();
}

RenderFX::SearchIndex::~SearchIndex()
{
    Clear();
}

template<typename T, typename U> inline bool hIsDifferentRef(const T &a, const U &b) { return a != b; }

void RenderFX::SearchIndex::Clear() throw()
{
    typedef gameswf::hash<gameswf::tu_string,
        gameswf::array<RenderFX::SearchIndex::Entry>*,
        gameswf::string_hash_functor<gameswf::tu_string> > Entries;

    Entries::iterator end = m_unk_0.end();
    for (Entries::iterator it = m_unk_0.begin(); hIsDifferentRef(it, end); ++it)
        gameswf::destruct(it->second);
    m_unk_0.clear();
}
