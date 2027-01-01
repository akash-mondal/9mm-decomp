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
    int total = 0;
    unsigned char *out = static_cast<unsigned char *>(dst);
    while (bytes > 0) {
        int avail = bd->m_buf_avail;
        if (avail == 0) {
            bd->m_buf_pos = bd->m_file->get_position();
            avail = bd->m_file->read_bytes(bd->m_buffer, 4096);
            bd->m_buf_avail = avail;
            bd->m_buf_read = 0;
            if (avail == 0) {
                return total;
            }
        }
        int n = avail <= bytes ? avail : bytes;
        std::memcpy(out, bd->m_buffer + bd->m_buf_read, static_cast<unsigned int>(n));
        out += n;
        bd->m_buf_avail -= n;
        bd->m_buf_read += n;
        bytes -= n;
        total += n;
    }
    return total;
}

int buffered_seek(int pos, void *appdata)
{
    buffered_file_data *bd = static_cast<buffered_file_data *>(appdata);
    int diff;
    const int target = pos;
    if ((bd->m_buf_avail == 0 && bd->m_buf_read == 0) || target < bd->m_buf_pos
        || static_cast<unsigned int>((diff = target - bd->m_buf_read - bd->m_buf_pos) + bd->m_buf_read) > 4095) {
        bd->m_file->set_position(pos);
        bd->m_buf_pos = bd->m_file->get_position();
        bd->m_buf_avail = 0;
        bd->m_buf_read = 0;
    } else {
        const int avail = bd->m_buf_avail;
        bd->m_buf_avail = avail - diff;
        bd->m_buf_read += diff;
    }
    return bd->m_buf_pos + bd->m_buf_read;
}

void tu_file::read_fully(membuf *buf, int bytes)
{
    int remaining = (bytes == -1) ? buf->m_unk_0 : bytes;
    int i = 0;
    while (!get_eof() && remaining > 0) {
        int got = read_bytes(static_cast<unsigned char *>(buf->m_unk_8) + i, remaining);
        if (get_error() != 0) {
            break;
        }
        if (got <= 0) {
            break;
        }
        i += got;
        remaining -= got;
    }
}

} // namespace gameswf
