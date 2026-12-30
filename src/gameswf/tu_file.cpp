#include "gameswf/tu_file.h"
#include "functions.h"
#include "globals.h"

gameswf::tu_file::tu_file(void *data, int (*a2)(void *, int, void *), int (*a3)(const void *, int, void *), int (*a4)(int, void *), int (*a5)(void *), int (*a6)(const void *), bool (*a7)(void *), int (*a8)(void *))
{
    m_unk_0 = data;
    m_unk_8 = a2;
    m_unk_C = a3;
    m_unk_10 = a4;
    m_unk_14 = a5;
    m_unk_18 = a6;
    m_unk_1C = a7;
    m_unk_20 = a8;
    m_unk_24 = 0;
}
