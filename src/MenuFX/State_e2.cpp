#include "game/MenuFX.h"
#include <string.h>

MenuFX::State::State(const char *name)
    : m_unk_48()
    , m_unk_50()
{
    strcpy(pad_8, name);
    m_unk_48 = 0;
    m_unk_50 = 0;
    m_unk_58 = 0;
}
