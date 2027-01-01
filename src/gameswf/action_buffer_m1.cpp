#include "gameswf/action_buffer.h"
#include "gameswf/counted_buffer.h"
#include "gameswf/array.h"
#include "gameswf/membuf.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/player.h"
#include "gameswf/tu_string.h"

namespace gameswf {

extern void log_error(const char *fmt, ...);

int action_buffer::process_decl_dict(int start_pc, int stop_pc, player *pl)
{
    counted_buffer *data = m_membuf.get_ptr();
    if (m_unk_4 == start_pc) {
        return 0;
    }

    if (m_unk_4 != -1) {
        log_error("error: process_decl_dict(%d, %d): decl_dict was already processed at %d\n",
                  start_pc, stop_pc, m_unk_4);
        return 0;
    }

    m_unk_4 = start_pc;

    const unsigned char *buf = static_cast<const unsigned char *>(data->m_unk_8);
    int i = start_pc + 2;
    int count = buf[start_pc + 3] | (buf[start_pc + 4] << 8);
    data->m_unk_14.resize(count);

    int j = 0;
    permanent_string_cache &cache = pl->m_permanent_string_cache;
    for (; j < count; ++j) {
        const tu_string **slot = &data->m_unk_14.m_unk_0[j];
        {
            const int p = i + 3;
            tu_string str(reinterpret_cast<const char *>(
                static_cast<const unsigned char *>(data->m_unk_8) + p));
            *slot = cache.get(str);
        }

        while (static_cast<const unsigned char *>(data->m_unk_8)[i + 3] != 0) {
            if (i >= stop_pc) {
                log_error("error: action buffer dict length exceeded\n");
                for (; j < count; ++j) {
                    const tu_string **slot2 = &data->m_unk_14.m_unk_0[j];
                    tu_string invalid("<invalid>");
                    *slot2 = cache.get(invalid);
                }
                return 0;
            }
            ++i;
        }
        ++i;
    }

    return 0;
}

}
