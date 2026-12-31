// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/hash.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/string_pointer.h"
#include "gameswf/string_pointer_hash_functor.h"
#include "gameswf/tu_string.h"
#include "functions.h"

namespace gameswf {

struct permanent_string;

tu_string *permanent_string_cache::get(const tu_string &name)
{
    typedef hash<string_pointer, permanent_string *, string_pointer_hash_functor<string_pointer> > table_type;
    table_type &table = *reinterpret_cast<table_type *>(this);

    string_pointer key;
    key.m_tu_string = const_cast<tu_string *>(&name);
    int index = table.find_index(key);
    if (index >= 0) {
        return reinterpret_cast<tu_string *>(table.E(index).second);
    }

    tu_string *interned = new (swf::MEM_HINT_0) tu_string(name);
    interned->m_flag |= 1;
    string_pointer own_key;
    own_key.m_tu_string = interned;
    table[own_key] = reinterpret_cast<permanent_string *>(interned);
    return interned;
}

} // namespace gameswf
