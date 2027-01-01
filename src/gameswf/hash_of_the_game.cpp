// The hash tables of gameswf for more types of the program.
#include "compatibility_include.h"
#include "base/container.h"

struct RenderFX {
    struct SearchIndex {
        struct Entry;
    };
};

namespace gameswf {

struct stream;
struct movie_definition_sub;

typedef hash<tu_stringi, tu_string, stringi_hash_functor<tu_stringi> > text_hash;
typedef hash<tu_string, array<RenderFX::SearchIndex::Entry> *, string_hash_functor<tu_string> > index_hash;
typedef void (*loader_function)(stream *, int, movie_definition_sub *);
typedef hash<int, loader_function, fixed_size_hash<int> > loader_hash;

template int text_hash::find_index(const tu_stringi &) const;
template void index_hash::clear();
template void loader_hash::set_capacity(int);

}
