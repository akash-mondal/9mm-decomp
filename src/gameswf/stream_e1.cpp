#include "gameswf/stream.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/tu_file.h"

void gameswf::stream::align()
{
    m_unk_9 = 0;
    m_unk_8 = 0;
}

int gameswf::stream::read_variable_count()
{
    unsigned char number = read_u8();
    if (number != 0xff) {
        return static_cast<unsigned int>(number);
    }
    return static_cast<unsigned int>(read_u16());
}

gameswf::stream::stream(gameswf::tu_file *a_tu_file, bool enabled)
{
    m_unk_0 = enabled;
    m_tu_file = a_tu_file;
    m_unk_8 = 0;
    m_unk_9 = 0;
    m_unk_C.m_unk_0 = 0;
    m_unk_C.m_unk_4 = 0;
    m_unk_C.m_unk_8 = 0;
    m_unk_C.m_unk_C = 0;
    m_unk_1C.m_unk_0 = 0;
    m_unk_1C.m_unk_4 = 0;
    m_unk_1C.m_unk_8 = 0;
    m_unk_1C.m_unk_C = 0;
    m_unk_1C.reserve(0x100);
}
