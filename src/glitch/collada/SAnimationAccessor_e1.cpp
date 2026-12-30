#include "glitch/collada/SAnimationAccessor.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::SAnimationAccessor::getOffsets() const
{
    return *reinterpret_cast<int *>(*reinterpret_cast<int *>(m_unk_0 + 0x1c) + 8);
}
