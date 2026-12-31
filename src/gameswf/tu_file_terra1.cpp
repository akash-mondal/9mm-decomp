// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Gangstar Vegas decompilation: github.com/Jaiden051/gangstar-vegas-decomp
#include "gameswf/membuf.h"
#include "gameswf/tu_file.h"
#include <cstring>

namespace gameswf {

struct buffered_file_data {
    tu_file *m_file;
    unsigned char m_buffer[4096];
    int m_buf_pos;
    int m_buf_avail;
    int m_buf_read;
};

int buffered_read(void *dst, int bytes, void *appdata)
{
    buffered_file_data *bd = static_cast<buffered_file_data *>(appdata);
    int remaining = bytes;
    int total = 0;
    unsigned char *out = static_cast<unsigned char *>(dst);
    while (remaining > 0) {
        if (bd->m_buf_avail == 0) {
            bd->m_buf_pos = bd->m_file->get_position();
            bd->m_buf_avail = bd->m_file->read_bytes(bd->m_buffer, 4096);
            bd->m_buf_read = 0;
            if (bd->m_buf_avail == 0) {
                return total;
            }
        }
        int n = bd->m_buf_avail <= remaining ? bd->m_buf_avail : remaining;
        remaining -= n;
        std::memcpy(out, bd->m_buffer + bd->m_buf_read, static_cast<unsigned int>(n));
        out += n;
        bd->m_buf_avail -= n;
        bd->m_buf_read += n;
        total += n;
    }
    return total;
}

int buffered_seek(int pos, void *appdata)
{
    buffered_file_data *bd = static_cast<buffered_file_data *>(appdata);
    if (bd->m_buf_avail != 0 || bd->m_buf_read != 0) {
        int delta = pos - bd->m_buf_pos;
        if (pos >= bd->m_buf_pos && static_cast<unsigned int>(delta) <= 4095u) {
            int diff = delta - bd->m_buf_read;
            bd->m_buf_read = delta;
            bd->m_buf_avail -= diff;
            return bd->m_buf_pos + bd->m_buf_read;
        }
    }
    bd->m_file->set_position(pos);
    int new_pos = bd->m_file->get_position();
    bd->m_buf_pos = new_pos;
    bd->m_buf_avail = 0;
    bd->m_buf_read = 0;
    return new_pos;
}

void tu_file::read_fully(membuf *buf, int bytes)
{
    int remaining = (bytes == -1) ? buf->m_unk_0 : bytes;
    for (int i = 0;;) {
        if (get_eof()) {
            break;
        }
        if (remaining <= 0) {
            break;
        }
        int got = read_bytes(static_cast<unsigned char *>(buf->m_unk_8) + i, remaining);
        if (get_error() != 0 || got <= 0) {
            break;
        }
        remaining -= got;
        i += got;
    }
}

} // namespace gameswf
