#include "gameswf/action_buffer.h"
#include "gameswf/array.h"
#include "gameswf/membuf.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/player.h"
#include "gameswf/tu_string.h"

namespace gameswf {

extern void log_error(const char *fmt, ...);

struct action_buffer_data : membuf {
    int m_ref_count;
    array<const tu_string *> m_dictionary;
};

int action_buffer::process_decl_dict(int start_pc, int stop_pc, player *pl)
{
    action_buffer_data *data = static_cast<action_buffer_data *>(m_membuf);
    if (m_unk_4 == start_pc) {
        return 0;
    }

    if (m_unk_4 != -1) {
        log_error("error: process_decl_dict(%d, %d): decl_dict was already processed at %d\n",
                  start_pc, stop_pc, m_unk_4);
        return 0;
    }

    m_unk_4 = start_pc;

    int i = start_pc + 2;
    int count = static_cast<const unsigned char *>(data->m_unk_8)[start_pc + 3] |
                (static_cast<const unsigned char *>(data->m_unk_8)[start_pc + 4] << 8);
    data->m_dictionary.resize(count);

    for (int j = 0; j < count; ++j) {
        tu_string str(reinterpret_cast<const char *>(
            static_cast<const unsigned char *>(data->m_unk_8) + i + 3));
        data->m_dictionary.m_unk_0[j] = pl->m_permanent_string_cache.get(str);

        while (static_cast<const unsigned char *>(data->m_unk_8)[i + 3] != 0) {
            if (i >= stop_pc) {
                log_error("error: action buffer dict length exceeded\n");
                for (; j < count; ++j) {
                    tu_string invalid("<invalid>");
                    data->m_dictionary.m_unk_0[j] = pl->m_permanent_string_cache.get(invalid);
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
