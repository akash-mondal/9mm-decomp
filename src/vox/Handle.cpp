#include "vox/Handle.h"
#include "vox/Handlable.h"
#include "functions.h"
#include "globals.h"

void vox::Handle::GetTimeStamp(unsigned int &value, unsigned int &value2) const
{
    value = m_unk_C;
    value2 = m_unk_10;
}

vox::Handlable *vox::Handle::GetObjectPointer() const
{
    return m_objectPointer;
}

void vox::Handle::SetTimeStamp(unsigned int value, unsigned int value2)
{
    m_unk_C = value;
    m_unk_10 = value2;
}
