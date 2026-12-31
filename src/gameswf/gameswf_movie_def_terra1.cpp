// Based on public-domain gameswf (tu-testbed): gameswf_movie_def.cpp
#include "gameswf/execute_tag.h"
#include "gameswf/import_info.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/movie_definition.h"
#include "gameswf/player.h"
#include "gameswf/rect.h"
#include "gameswf/root.h"
#include "gameswf/stream.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/stringi_pointer.h"
#include "gameswf/tu_file.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/weak_ptr.h"
#include "functions.h"
#include <cstring>

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

void free_internal(void *memory, unsigned long size);

template<typename T> __attribute__((noinline)) void destruct(const T *object)
{
    if (object) {
        object->~T();
        free_internal(const_cast<T *>(object), 0);
    }
}

typedef void (*loader_function)(stream *, int, movie_definition_sub *);
static hash<int, loader_function, fixed_size_hash<int> > s_tag_loaders;
// Keep s_tag_loaders referenced so GCC emits the exact static symbol.
void ensure_s_tag_loaders_ref(int tag, loader_function fn) { s_tag_loaders.set(tag, fn); }

namespace {
const int CACHE_FILE_VERSION = 6;
}

int movie_def_impl::add_frame_name(const char *name)
{
    player *p = reinterpret_cast<weak_ptr<player> *>(&static_cast<character_def *>(this)->m_unk_18)->get_ptr();
    tu_string s(name);
    const tu_string *n = p->m_permanent_string_cache.get(s);
    stringi_pointer key;
    key.m_tu_string = const_cast<tu_string *>(n);
    m_unk_74.add(key, m_unk_3C);
    return 0;
}

void movie_def_impl::add_init_action(int sprite_id, execute_tag *e)
{
    (void)sprite_id;
    m_unk_64[m_unk_3C].push_back(e);
    m_has_init_actions = true;
}

movie_def_impl::~movie_def_impl()
{
    m_unk_41 = true;
    if (m_unk_E4) {
        free_internal(reinterpret_cast<void *>(m_unk_E4), 0);
    }
    for (int i = 0, n = m_unk_54.size(); i < n; i++) {
        for (int j = 0, m = m_unk_54[i].size(); j < m; j++) {
            destruct(m_unk_54[i][j]);
        }
    }
    for (int i = 0, n = m_unk_64.size(); i < n; i++) {
        for (int j = 0, m = m_unk_64[i].size(); j < m; j++) {
            destruct(m_unk_64[i][j]);
        }
    }
}

void movie_def_impl::visit_imported_movies(movie_definition::import_visitor *visitor)
{
    hash<tu_stringi, bool, stringi_hash_functor<tu_stringi> > visited;
    for (int i = 0, n = m_unk_7C.size(); i < n; i++) {
        import_info &inf = m_unk_7C[i];
        const tu_stringi &url = *reinterpret_cast<const tu_stringi *>(static_cast<const tu_string *>(&inf));
        if (visited.find(url) == visited.end()) {
            visitor->visit(inf.c_str());
            visited.set(url, true);
        }
    }
}

void movie_def_impl::output_cached_data(tu_file *out, const cache_options &options)
{
    char header[5];
    std::strcpy(header, "gscX");
    header[3] = CACHE_FILE_VERSION;
    out->write_bytes(header, 4);

    typedef hash<int, smart_ptr<character_def>, fixed_size_hash<int> > CharHash;
    for (CharHash::iterator it = m_unk_44.begin(); it != m_unk_44.end(); ++it) {
        out->write_le16(static_cast<unsigned short>(it->first));
        it->second->output_cached_data(out, options);
    }
    out->write_le16(static_cast<unsigned short>(static_cast<short>(-1)));
}

void movie_def_impl::input_cached_data(tu_file *in)
{
    unsigned char header[4];
    in->read_bytes(header, 4);
    if (header[0] != 'g' || header[1] != 's' || header[2] != 'c') {
        log_error("cache file does not have the correct format; skipping\n");
        return;
    } else if (header[3] != CACHE_FILE_VERSION) {
        log_error("cached data is version %d, but we require version %d; skipping\n", int(header[3]), CACHE_FILE_VERSION);
        return;
    }

    for (;;) {
        if (in->get_error() != 0) {
            log_error("error reading cache file (characters); skipping\n");
            return;
        }
        if (in->get_eof()) {
            log_error("unexpected eof reading cache file (characters); skipping\n");
            return;
        }
        short id = static_cast<short>(in->read_le16());
        if (id == -1) {
            break;
        }
        smart_ptr<character_def> ch;
        m_unk_44.get(id, &ch);
        if (ch != 0) {
            ch->input_cached_data(in);
        } else {
            log_error("sync error in cache file (reading characters)!  Skipping rest of cache data.\n");
            return;
        }
    }
}

void movie_def_impl::read_tags()
{
    while (static_cast<unsigned int>(m_stream->get_position()) < static_cast<unsigned int>(m_file_bytes) && !m_unk_41) {
        int tag_type = m_stream->open_tag();
        loader_function lf = 0;
        if (tag_type == 1) {
            m_unk_3C++;
            is_multithread();
        } else if (s_tag_loaders.get(tag_type, &lf)) {
            (*lf)(m_stream, tag_type, this);
        } else {
            log_msg("*** no tag loader for type %d\n", tag_type);
        }
        m_stream->close_tag();
        if (tag_type == 0) {
            if (static_cast<unsigned int>(m_stream->get_position()) != static_cast<unsigned int>(m_file_bytes)) {
                log_msg("warning: hit stream-end tag, but not at the end of the file yet; stopping for safety\n");
                break;
            }
        }
        m_loaded_bytes = m_stream->get_position();
    }

    if (m_jpeg_loader) {
        delete m_jpeg_loader;
        m_jpeg_loader = 0;
    }
    if (m_unk_DC) {
        delete m_unk_DC;
    }
    delete m_stream;
    delete m_unk_E0;
}

void movie_def_impl::read(tu_file *in)
{
    m_unk_E0 = in;
    unsigned int file_start_pos = in->get_position();
    unsigned int header = in->read_le32();
    unsigned int file_length = in->read_le32();
    m_file_bytes = file_start_pos + file_length;

    m_version = (header >> 24) & 255;
    if ((header & 0x0FFFFFF) != 0x00535746 && (header & 0x0FFFFFF) != 0x00535743) {
        log_error("gameswf::movie_def_impl::read() -- file does not start with a SWF header!\n");
        return;
    }
    bool compressed = (header & 255) == 'C';

    m_unk_DC = 0;
    if (compressed) {
        in = zlib_adapter::make_inflater(in);
        m_unk_DC = in;
        m_file_bytes = file_length - 8;
    } else {
        in = reinterpret_cast<tu_file *>(get_buffered_file(in));
        m_unk_DC = in;
    }

    m_stream = new (static_cast<swf::MemHint>(0)) stream(in, compressed);
    m_rect.read(m_stream);
    m_frame_rate = m_stream->read_u16() / 256.0f;
    unsigned short frames = m_stream->read_u16();
    m_unk_38 = frames ? frames : 1;
    m_unk_54.resize(get_frame_count());
    m_unk_64.resize(get_frame_count());
    read_tags();
}

} // namespace gameswf
