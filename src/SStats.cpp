#include "game/SStats.h"
#include "glitch/io/IAttributes.h"

void SStats::reset(glitch::io::IAttributes *attributes)
{
    if (attributes)
    {
        attributes->setAttribute("calls", m_unk_0);
        attributes->setAttribute("culled", m_unk_4);
    }

    m_unk_4 = 0;
    m_unk_0 = 0;
}
