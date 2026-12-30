#include "glitch/collada/IAnimationSetTemplate.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::IAnimationSetTemplate::setUnAdded()
{
    unsigned int i;
    for (i = 0; i < static_cast<unsigned int>((m_unk_8 - m_unk_4) >> 2); i = i + 1) {
        **reinterpret_cast<char **>(m_unk_4 + i * 4) = 0;
        *reinterpret_cast<unsigned int *>(*reinterpret_cast<int *>(m_unk_4 + i * 4) + 0xc) = 0;
    }
}
