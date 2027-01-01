// The table of the characters by their names.
#include "compatibility_include.h"
#define private public
#include "base/container.h"
#undef private

namespace gameswf {

struct character;

// Here the original has the hash of the text inside compute_hash.
template<> struct string_pointer_hash_functor<stringi_pointer> {
    __attribute__((always_inline)) size_t operator()(const stringi_pointer &key) const
    {
        const tu_string *text = key.m_string;
        if (text->m_hash == -1)
            text->m_hash = bernstein_hash_case_insensitive(text->get_buffer(), text->length());
        return text->m_hash;
    }
};

typedef hash<stringi_pointer, character *, string_pointer_hash_functor<stringi_pointer> > character_hash;

template size_t character_hash::compute_hash(const stringi_pointer &) const;

}
