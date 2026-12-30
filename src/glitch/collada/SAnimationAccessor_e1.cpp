#include "glitch/collada/SAnimationAccessor.h"
#include "functions.h"
#include "globals.h"

const float *glitch::collada::SAnimationAccessor::getOffsets() const
{
    return *reinterpret_cast<int *>(*reinterpret_cast<int *>(m_unk_0 + 0x1c) + 8);
}

int glitch::collada::SAnimationAccessor::getChannelsCount() const
{
    return *reinterpret_cast<int *>(m_unk_0 + 0xc);
}

const void *glitch::collada::SAnimationAccessor::getDefaultValue() const
{
    return *reinterpret_cast<int *>(*reinterpret_cast<int *>(m_unk_0 + 0x18) + 8);
}

const float *glitch::collada::SAnimationAccessor::getScales() const
{
    return *reinterpret_cast<int *>(*reinterpret_cast<int *>(m_unk_0 + 0x1c) + 4);
}

bool glitch::collada::SAnimationAccessor::hasDefaultValue() const
{
    return *reinterpret_cast<int *>(m_unk_0 + 0x18) != 0;
}
