#include "game/_ROOM_INFO.h"
#include "functions.h"
#include "globals.h"

_ROOM_INFO::~_ROOM_INFO()
{
    if (m_unk_4) {
        delete m_unk_4;
        m_unk_4 = 0;
    }
    if (m_unk_8) {
        delete m_unk_8;
        m_unk_8 = 0;
    }
    if (m_unk_20) {
        delete m_unk_20;
        m_unk_20 = 0;
    }
}
