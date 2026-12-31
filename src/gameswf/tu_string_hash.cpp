// gameswf/tu_string_hash.cpp
// The hash of a string without regard to upper and lower case, after utility.h of the public domain library gameswf (tu-testbed, revision 1714).
#include "gameswf/tu_string.h"

namespace gameswf {

enum { HASH_NOT_COMPUTED = 0xffffff };

static inline unsigned int ToLower(unsigned char c)
{
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

static inline int bernstein_hash_case_insensitive(const void *data_in, int size, unsigned int seed = 5381)
{
    const unsigned char *data = static_cast<const unsigned char *>(data_in);
    unsigned int h = seed;
    while (size > 0) {
        size--;
        h = ((h << 5) + h) ^ ToLower(data[size]);
    }
    return h;
}

int tu_string::get_hashi() const
{
    if (m_hash == HASH_NOT_COMPUTED)
        m_hash = bernstein_hash_case_insensitive(get_buffer(), size());
    return static_cast<int>(m_unk_10 << 8) >> 8;
}

}
